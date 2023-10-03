#define SD_JOURNAL_SUPPRESS_LOCATION

#include "deep/log/detail/journal.hpp"

#include "systemd/sd-journal.h"

namespace {

const char *level_to_char(deep::log::level level)
{
    switch (level) {
    case deep::log::level::critical: return "2";
    case deep::log::level::error: return "3";
    case deep::log::level::warning: return "4";
    case deep::log::level::information: return "6";
    case deep::log::level::debug: return "7";
    }

    return "0";
}

class iovec_array
{
    iovec *get_pointer()
    {
        if (this->ptr_ == nullptr) {
            if (this->array_size_ < std::extent<decltype(this->array_)>::value)
                return &this->array_[this->array_size_++];

            this->allocated_size_ = 32;
            this->ptr_ = static_cast<iovec *>(std::malloc(sizeof (iovec) * this->allocated_size_));

            this->ptr_size_ = this->array_size_;
            std::memcpy(this->ptr_, this->array_, sizeof (iovec) * this->array_size_);

            return &this->ptr_[this->ptr_size_++];
        }

        if (this->ptr_size_ == this->allocated_size_) {
            this->allocated_size_ += 16;
            this->ptr_ = static_cast<iovec *>(std::realloc(this->ptr_, sizeof (iovec) * this->allocated_size_));
        }

        return &this->ptr_[this->ptr_size_++];
    }

    std::size_t copy_upper(char *ptr, deep::core::string_view str) const
    {
        std::size_t bytes_written = 0;

        for (std::size_t i = 0; i < str.size(); i++) {
            if (str[i] >= 'a' && str[i] <= 'z')
                ptr[i] = str[i] - 32;
            else
                ptr[i] = str[i];

            bytes_written++;
        }

        return bytes_written;
    }

public:
    iovec_array() : array_{}, array_size_{0}, ptr_{nullptr}, ptr_size_{0}, allocated_size_{0} {}
    iovec_array(const iovec_array &) = delete;
    iovec_array(iovec_array &&) = delete;
    ~iovec_array()
    {
        iovec *tmp_ptr = nullptr;
        std::size_t tmp_size = 0;

        if (this->ptr_ != nullptr) {
            tmp_ptr = this->ptr_;
            tmp_size = this->ptr_size_;
        } else {
            tmp_ptr = this->array_;
            tmp_size = this->array_size_;
        }

        for (std::size_t index = 0; index < tmp_size; index++)
            std::free(tmp_ptr[index].iov_base);

        if (this->ptr_ != nullptr)
            std::free(this->ptr_);
    }

    iovec_array &operator=(const iovec_array &) = delete;
    iovec_array &operator=(iovec_array &&) = delete;

    void push_back(deep::core::string_view name, deep::core::string_view value)
    {
        std::size_t index = 0;
        std::size_t required_size = name.size() + value.size() + 1;

        char *ptr = static_cast<char *>(std::calloc(required_size, sizeof(char)));

        index += this->copy_upper(ptr, name);

        std::memcpy(&ptr[index], "=", 1);
        index++;

        std::memcpy(&ptr[index], value.data(), value.size());

        iovec iov;
        iov.iov_base = ptr;
        iov.iov_len = required_size;

        *this->get_pointer() = std::move(iov);
    }

    void push_back(deep::core::string_view cat, deep::core::string_view name, deep::core::string_view value)
    {
        std::size_t index = 0;
        std::size_t required_size = cat.size() + name.size() + value.size() + 3;

        char *ptr = static_cast<char *>(std::calloc(required_size, sizeof(char)));

        index += this->copy_upper(ptr, name);

        std::memcpy(&ptr[index], "=", 1);
        index++;

        std::memcpy(&ptr[index], cat.data(), cat.size());
        index += cat.size();

        std::memcpy(&ptr[index], ": ", 2);
        index += 2;

        std::memcpy(&ptr[index], value.data(), value.size());

        iovec iov;
        iov.iov_base = ptr;
        iov.iov_len = required_size;

        *this->get_pointer() = std::move(iov);
    }

    iovec *data()
    {
        if (this->ptr_ == nullptr)
            return this->array_;

        return this->ptr_;
    }

    std::size_t size()
    {
        if (this->ptr_ == nullptr)
            return this->array_size_;

        return this->ptr_size_;
    }

private:
    iovec array_[16];
    std::size_t array_size_;

    iovec *ptr_;
    std::size_t ptr_size_;
    std::size_t allocated_size_;
};

class journal_log : public deep::log::detail::backend_logger
{
public:
    journal_log(const deep::log::category &cat, const deep::log::level &level, deep::core::string_view message)
    {
        this->array_.push_back(cat.name(), "MESSAGE", message);
        this->array_.push_back("PRIORITY", level_to_char(level));
        this->array_.push_back("CATEGORY", cat.name());
    }

    void add_argument(deep::core::string_view name, deep::core::string_view value) override
    {
        this->array_.push_back(name, value);
    }

    void finish() override
    {
        int error = sd_journal_sendv(this->array_.data(), static_cast<int>(this->array_.size()));
        if (error)
            return;
    }

private:
    iovec_array array_;
};

}

std::unique_ptr<deep::log::detail::backend_logger> deep::log::detail::journal::create_log(const deep::log::category &cat, const deep::log::level &level, deep::core::string_view message)
{
    return std::make_unique<journal_log>(cat, level, message);
}
