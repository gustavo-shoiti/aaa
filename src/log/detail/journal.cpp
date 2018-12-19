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

class dynamic_buffer
{
    std::size_t size_to_alloc(std::size_t required_size)
    {
        if (required_size > 1024) {
            unsigned long mod = required_size % 1024;
            required_size += 1024 - mod;
            return required_size;
        }

        return 1024;
    }

    char *get_pointer(std::size_t required_size)
    {
        if (required_size < (std::extent<decltype (this->array_)>::value - this->array_size_)) {
            std::size_t index = this->array_size_;
            this->array_size_ += required_size;
            return &this->array_[index];
        }

        if (this->ptr_ == nullptr) {
            this->allocated_size_ += size_to_alloc(required_size);
            this->ptr_ = static_cast<char *>(std::malloc(this->allocated_size_));

        } else if (required_size > (this->allocated_size_ - this->ptr_size_)) {
            this->allocated_size_ += size_to_alloc(required_size);
            this->ptr_ = static_cast<char *>(std::realloc(this->ptr_, this->allocated_size_));
        }

        std::size_t index = this->ptr_size_;
        this->ptr_size_ += required_size;
        return &this->ptr_[index];
    }

public:
    dynamic_buffer() : array_{}, array_size_{0}, ptr_{nullptr}, ptr_size_{0}, allocated_size_{0} {}
    dynamic_buffer(const dynamic_buffer &) = delete;
    dynamic_buffer(dynamic_buffer &&) = delete;
    ~dynamic_buffer()
    {
        if (this->ptr_ != nullptr)
            std::free(this->ptr_);
    }

    dynamic_buffer &operator=(const dynamic_buffer &) = delete;
    dynamic_buffer &operator=(dynamic_buffer &&) = delete;

    iovec append(const char *name, std::size_t name_size, const char *value, std::size_t value_size)
    {
        char tmp_name[name_size];
        for (std::size_t i = 0; i < name_size; i++) {
            if (name[i] >= 'a' && name[i] <= 'z')
                tmp_name[i] = name[i] - 32;
            else
                tmp_name[i] = name[i];
        }

        std::size_t index = 0;

        std::size_t required_size = name_size + value_size + 1;

        char *ptr = this->get_pointer(required_size);

        std::memcpy(ptr, tmp_name, name_size);
        index += name_size;

        std::memcpy(&ptr[index], "=", 1);
        index++;

        std::memcpy(&ptr[index], value, value_size);

        iovec iov;
        iov.iov_base = ptr;
        iov.iov_len = required_size;

        return iov;
    }

    iovec append(const char *cat, std::size_t cat_size, const char *name, std::size_t name_size, const char *value, std::size_t value_size)
    {
        char tmp_name[name_size];
        for (std::size_t i = 0; i < name_size; i++) {
            if (name[i] >= 'a' && name[i] <= 'z')
                tmp_name[i] = name[i] - 32;
            else
                tmp_name[i] = name[i];
        }

        std::size_t index = 0;

        std::size_t required_size = cat_size + name_size + value_size + 3;

        char *ptr = this->get_pointer(required_size);

        std::memcpy(ptr, tmp_name, name_size);
        index += name_size;

        std::memcpy(&ptr[index], "=", 1);
        index++;

        std::memcpy(&ptr[index], cat, cat_size);
        index += cat_size;

        std::memcpy(&ptr[index], ": ", 2);
        index += 2;

        std::memcpy(&ptr[index], value, value_size);

        iovec iov;
        iov.iov_base = ptr;
        iov.iov_len = required_size;

        return iov;
    }

    iovec append(const char *name, const char *value)
    {
        return this->append(name, strlen(name), value, strlen(value));
    }

    iovec append(const deep::log::category &cat, const char *name, const char *value)
    {
        return this->append(cat.name(), strlen(cat.name()), name, strlen(name), value, strlen(value));
    }

private:
    char array_[2048];
    std::size_t array_size_;

    char *ptr_;
    std::size_t ptr_size_;
    std::size_t allocated_size_;
};

class iovec_array
{
    iovec *get_pointer()
    {
        if (this->ptr_ == nullptr) {
            if (this->array_size_ < sizeof (this->array_) / sizeof (*this->array_))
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

public:
    iovec_array() : array_{}, array_size_{0}, ptr_{nullptr}, ptr_size_{0}, allocated_size_{0} {}
    iovec_array(const iovec_array &) = delete;
    iovec_array(iovec_array &&) = delete;
    ~iovec_array()
    {
        if (this->ptr_ != nullptr)
            std::free(this->ptr_);
    }

    iovec_array &operator=(const iovec_array &) = delete;
    iovec_array &operator=(iovec_array &&) = delete;

    void push_back(const iovec &iov)
    {
        *this->get_pointer() = iov;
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
    journal_log(const deep::log::category &cat, const deep::log::level &level, const char *message, std::size_t message_size)
    {
        this->array_.push_back(this->buffer_.append(cat.name(), strlen(cat.name()), "MESSAGE", 7, message, message_size));
        this->array_.push_back(this->buffer_.append("PRIORITY", level_to_char(level)));
        this->array_.push_back(this->buffer_.append("CATEGORY", cat.name()));
    }

    void add_argument(const char *name, const char *value) override
    {
        this->array_.push_back(this->buffer_.append(name, value));
    }

    void finish() override
    {
        int error = sd_journal_sendv(this->array_.data(), static_cast<int>(this->array_.size()));
        if (error)
            return;
    }

private:
    iovec_array array_;
    dynamic_buffer buffer_;
};

}

void deep::log::detail::journal::initialize(deep::core::result::stack &)
{
}

std::unique_ptr<deep::log::detail::backend_logger> deep::log::detail::journal::create_log(const deep::log::category &cat, const deep::log::level &level, const char *message, std::size_t message_size)
{
    return std::make_unique<journal_log>(cat, level, message, message_size);
}

void deep::log::detail::journal::finalize()
{
}
