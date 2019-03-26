#include "deep/log/detail/syslog.hpp"

#include "deep/core/string_converter.hpp"

#include <syslog.h>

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

int level_to_int(deep::log::level level)
{
    switch (level) {
    case deep::log::level::critical: return 2;
    case deep::log::level::error: return 3;
    case deep::log::level::warning: return 4;
    case deep::log::level::information: return 6;
    case deep::log::level::debug: return 7;
    }

    return 0;
}

class syslog_json
{
    std::size_t size_to_alloc(std::size_t required_size)
    {
        if (required_size > 1024) {
            unsigned long r = required_size % 1024;
            required_size += 1024 - r;
            return required_size;
        }

        return 1024;
    }

    char *get_pointer(std::size_t &begin, std::size_t required_size)
    {
        if (this->ptr_ == nullptr && required_size < ((sizeof (this->array_) / sizeof (*this->array_)) - this->array_size_)) {
            begin = this->array_size_;
            this->array_size_ += required_size;
            return this->array_;
        }

        if (this->ptr_ == nullptr) {
            this->allocated_size_ += size_to_alloc(required_size + this->array_size_ + 2);
            this->ptr_ = static_cast<char *>(std::malloc(this->allocated_size_));

            this->ptr_size_ += this->array_size_;
            std::memcpy(this->ptr_, this->array_, this->array_size_);

        } else if (required_size > (this->allocated_size_ - this->ptr_size_)) {
            this->allocated_size_ += size_to_alloc(required_size);
            this->ptr_ = static_cast<char *>(std::realloc(this->ptr_, this->allocated_size_));
        }

        begin = this->ptr_size_;
        this->ptr_size_ += required_size;
        return this->ptr_;
    }

public:
    syslog_json() : array_{}, array_size_{0}, ptr_{nullptr}, ptr_size_{0}, allocated_size_{0} {}
    syslog_json(const syslog_json &) = delete;
    syslog_json(syslog_json &&) = delete;
    ~syslog_json()
    {
        if (this->ptr_ != nullptr)
            std::free(this->ptr_);
    }

    syslog_json &operator=(const syslog_json &) = delete;
    syslog_json &operator=(syslog_json &&) = delete;

    char *append(deep::core::string_view str)
    {
        std::size_t begin = 0;
        char *ptr = get_pointer(begin, str.size());

        std::memcpy(&ptr[begin], str.data(), str.size());

        return ptr;
    }

    char *add_member(deep::core::string_view key, deep::core::string_view value)
    {
        if (!this->array_size_ && !this->ptr_size_)
            this->append("{");
        else
            this->append(", ");

        this->append("\"");

        this->append(key);

        this->append("\": \"");

        this->append(value);

        return this->append("\"");
    }

private:
    char array_[2048];
    std::size_t array_size_;

    char *ptr_;
    std::size_t ptr_size_;
    std::size_t allocated_size_;
};

class logger_json : public deep::log::detail::backend_logger
{
public:
    logger_json(const deep::log::category &cat, const deep::log::level &level, deep::core::string_view message)
    {
        this->level_ = level;

        this->json_.append("{ \"message\": \"");
        this->json_.append(cat.name());
        this->json_.append(": ");
        this->json_.append(message);
        this->json_.append("\"");

        this->json_.add_member("priority", level_to_char(level));
        this->json_.add_member("category", cat.name());
    }

    void add_argument(deep::core::string_view name, deep::core::string_view value) override
    {
        this->json_.add_member(name, value);
    }

    void finish() override
    {
        syslog(level_to_int(this->level_), "%s", this->json_.append("}\0"));
    }

private:
    deep::log::level level_;
    syslog_json json_;
};

}

void deep::log::detail::syslog::initialize(deep::core::result::stack &)
{
    openlog(nullptr, LOG_NDELAY, LOG_USER);
}

std::unique_ptr<deep::log::detail::backend_logger> deep::log::detail::syslog::create_log(const deep::log::category &cat, const deep::log::level &level, deep::core::string_view message)
{
    return std::make_unique<logger_json>(cat, level, message);
}

void deep::log::detail::syslog::finalize()
{
    closelog();
}
