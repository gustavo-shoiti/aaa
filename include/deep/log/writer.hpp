#ifndef DEEP_LOG_WRITER_HPP_INCLUDED
#define DEEP_LOG_WRITER_HPP_INCLUDED

#include "config.hpp"
#include "category.hpp"

#include "deep/core/text_formatter.hpp"
#include "deep/core/string_converter.hpp"
#include "deep/core/pimpl.hpp"

#include <memory>

namespace deep {
namespace log {
DEEPBASE_VERSIONNAMESPACE_BEGIN

//namespace detail {

//class dynamic_buffer;

//struct arg_ctx
//{
//    arg_ctx() = default;
//    explicit arg_ctx(deep::log::detail::dynamic_buffer *buffer, std::size_t buffer_size, std::size_t index)
//        : buffer_{buffer}, buffer_size_{buffer_size}, index_{index} {}

//    char *data() const;
//    std::size_t size() const;
//    std::size_t index() const;

//private:
//    deep::log::detail::dynamic_buffer *buffer_;
//    std::size_t buffer_size_;
//    std::size_t index_;
//};

//class dynamic_buffer
//{
//    std::size_t size_to_alloc(std::size_t required_size)
//    {
//        if (required_size > 1024) {
//            unsigned long mod = required_size % 1024;
//            required_size += 1024 - mod;
//            return required_size;
//        }

//        return 1024;
//    }

//    char *get_pointer(std::size_t &index, std::size_t required_size)
//    {
//        if (required_size < (std::extent<decltype (this->array_)>::value - this->array_size_)) {
//            index = this->array_size_;
//            this->array_size_ += required_size;
//            return this->array_;
//        }

//        if (this->ptr_ == nullptr) {
//            this->allocated_size_ += size_to_alloc(required_size);
//            this->ptr_ = static_cast<char *>(std::malloc(this->allocated_size_));

//        } else if (required_size > (this->allocated_size_ - this->ptr_size_)) {
//            this->allocated_size_ += size_to_alloc(required_size);
//            this->ptr_ = static_cast<char *>(std::realloc(this->ptr_, this->allocated_size_));
//        }

//        index = this->ptr_size_;
//        this->ptr_size_ += required_size;
//        return this->ptr_;
//    }

//public:
//    dynamic_buffer() : array_{}, array_size_{0}, ptr_{nullptr}, ptr_size_{0}, allocated_size_{0} {}
//    dynamic_buffer(const dynamic_buffer &) = delete;
//    dynamic_buffer(dynamic_buffer &&) = delete;
//    ~dynamic_buffer()
//    {
//        if (this->ptr_ != nullptr)
//            std::free(this->ptr_);
//    }

//    dynamic_buffer &operator=(const dynamic_buffer &) = delete;
//    dynamic_buffer &operator=(dynamic_buffer &&) = delete;

//    template <std::size_t N>
//    deep::log::detail::arg_ctx append(const char (&value)[N])
//    {
//        std::size_t index;

//        std::size_t required_size;
//        if (value[N - 1] == '\0')
//            required_size = N - 1;
//        else
//            required_size = N;

//        char * c = this->get_pointer(index, required_size);

//        std::memcpy(&c[index], value, required_size);

//        return deep::log::detail::arg_ctx(this, required_size, index);
//    }

//    deep::log::detail::arg_ctx prepare(std::size_t required_size)
//    {
//        std::size_t index;

//        this->get_pointer(index, required_size);

//        return deep::log::detail::arg_ctx(this, required_size, index);
//    }

//    char *array_data()
//    {
//        return this->array_;
//    }

//    char *pointer_data()
//    {
//        return this->ptr_;
//    }

//private:
//    char array_[2048];
//    std::size_t array_size_;

//    char *ptr_;
//    std::size_t ptr_size_;
//    std::size_t allocated_size_;
//};

//bool DEEPBASE_LOG_VISIBILITY_FUNCTION send(const char *message, deep::log::level level, deep::log::detail::arg_ctx *args, std::size_t size);

//bool DEEPBASE_LOG_VISIBILITY_FUNCTION test_is_enabled(deep::log::level level, const deep::log::category &category);

//} /* detail */

//template <typename T>
//struct argument
//{
//public:
//    template <std::size_t N>
//    explicit argument(const char (&name)[N], T value) : array_{name}, array_size_{N}, value_{value}
//    {
//    }

//    char *name() const
//    {
//        return this->array_;
//    }

//    std::size_t name_size() const
//    {
//        return this->array_size_;
//    }

//    T value() const
//    {
//        return this->value_;
//    }

//private:
//    char array_[256];
//    std::size_t array_size_;

//    T value_;
//};

//struct flush {};

//struct write_log
//{
//    std::size_t size_to_alloc(std::size_t required_size)
//    {
//        if (required_size > 256) {
//            unsigned long r = required_size % 256;
//            required_size += 256 - r;
//            return required_size;
//        }

//        return 256;
//    }

//    char *get_pointer(std::size_t required_size)
//    {
//        if (required_size < std::extent<decltype (this->array_message_)>::value) {
//            this->array_size_ = required_size;
//            return this->array_message_;
//        }

//        this->allocated_size_ = size_to_alloc(required_size);
//        this->ptr_message_ = static_cast<char *>(std::malloc(this->allocated_size_));
//        this->ptr_size_ = required_size;

//        return this->ptr_message_;
//    }

//public:
//    write_log() = delete;

//    explicit write_log(const deep::log::category &cat, const char *message) : category_{cat}, array_message_{},
//                                                                          array_size_{0}, ptr_message_{nullptr}, ptr_size_{0}, allocated_size_{0}, ctx_size_{0}
//    {
//        std::memcpy(this->get_pointer(N), message, N);
//    }

//    ~write_log()
//    {
//        if (this->ptr_message_ != nullptr)
//            std::free(this->ptr_message_);
//    }

//    template <typename T>
//    write_log &operator<<(const deep::log::argument<T> &argument)
//    {
//        if (!deep::log::detail::test_is_enabled(this->level_, this->category_))
//            return *this;

//        char c[1024];
//        deep::core::result_status rs;

//        deep::core::to_string(c, 1024, argument.value(), rs);
//        if (rs.has_failed())
//            return *this;

//        this->ctx_[ctx_size_++] = this->buffer_.append(argument.name());
//        this->ctx_[ctx_size_++] = this->buffer_.append(c);
//    }

//private:
//    deep::log::category category_;
//    deep::log::level level_;

//    char array_message_[256];
//    std::size_t array_size_;

//    char *ptr_message_;
//    std::size_t ptr_size_;
//    std::size_t allocated_size_;

//    deep::log::detail::dynamic_buffer buffer_;

//    std::vector<deep::log::detail::arg_ctx> ctx_;
//    deep::log::detail::arg_ctx ctx_[32];
//    std::size_t ctx_size_;
//};

namespace detail {

template <typename T>
struct DEEPBASE_LOG_VISIBILITY_HIDDEN argument
{
    explicit argument(const char *name, T value) : name_{name}, value_{value} {}

    const char *name() const
    {
        return this->name_;
    }

    T value() const
    {
        return this->value_;
    }

private:
    const char *name_;
    T value_;
};

class DEEPBASE_LOG_VISIBILITY_HIDDEN backend_logger
{
public:
    virtual ~backend_logger();

    virtual void add_argument(const char *name, const char *value) = 0;
    virtual void finish() = 0;
};

} /* detail */

template <typename T>
DEEPBASE_LOG_VISIBILITY_FUNCTIONTEMPLATE deep::log::detail::argument<T> make_argument(const char *name, T &&value)
{
    return deep::log::detail::argument<T>(name, value);
}

template <typename T>
DEEPBASE_LOG_VISIBILITY_FUNCTIONTEMPLATE deep::log::detail::argument<T> make_argument(const char *name, const T &value)
{
    return deep::log::detail::argument<T>(name, value);
}

struct DEEPBASE_LOG_VISIBILITY_CLASS flush {};

struct DEEPBASE_LOG_VISIBILITY_CLASS logger
{
    explicit logger(const deep::log::category &cat, const deep::log::level &level, const char *message, std::size_t size);

    logger();
    logger(const logger &) = delete;
    logger(logger &&);
    ~logger();

    logger &operator=(const logger &) = delete;
    logger &operator=(logger &&);

    template <typename T>
    logger &operator<<(const deep::log::detail::argument<T> &arg)
    {
        char array[256]{};
        char *ptr = nullptr;
        deep::core::converter_status cs;
        std::size_t available_size = std::extent<decltype (array)>::value;

        do {
            if (cs == deep::core::converter_status::insufficient_buffer) {
                if (ptr == nullptr)
                    ptr = static_cast<char *>(std::malloc(available_size));
                else
                    ptr = static_cast<char *>(std::realloc(ptr, available_size));

                cs = deep::core::to_chars(ptr, available_size, arg.value());

            } else
                cs = deep::core::to_chars(array, available_size, arg.value());

            if (cs != deep::core::converter_status::success &&
                cs != deep::core::converter_status::insufficient_buffer) {
                    *this << deep::log::flush{};
                    return *this;
            }

        } while (cs != deep::core::converter_status::success);

        this->add_argument(arg.name(), array);
        return *this;
    }

    void operator<<(const deep::log::flush &);

    void add_argument(const char *name, const char *value);

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger critical(const deep::log::category &cat, const std::string &message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger critical(const deep::log::category &cat, const char *message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger critical(const deep::log::category &cat, const char *message, std::size_t size);
template <typename... Args>
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger critical(const deep::log::category &cat, const char *message, Args... args)
{
    return deep::log::critical(cat, deep::core::format(message, args...));
}


DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger error(const deep::log::category &cat, const std::string &message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger error(const deep::log::category &cat, const char *message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger error(const deep::log::category &cat, const char *message, std::size_t size);
template <typename... Args>
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger error(const deep::log::category &cat, const char *message, Args... args)
{
    return deep::log::error(cat, deep::core::format(message, args...));
}

DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger warning(const deep::log::category &cat, const std::string &message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger warning(const deep::log::category &cat, const char *message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger warning(const deep::log::category &cat, const char *message, std::size_t size);
template <typename... Args>
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger warning(const deep::log::category &cat, const char *message, Args... args)
{
    return deep::log::warning(cat, deep::core::format(message, args...));
}

DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger information(const deep::log::category &cat, const std::string &message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger information(const deep::log::category &cat, const char *message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger information(const deep::log::category &cat, const char *message, std::size_t size);
template <typename... Args>
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger information(const deep::log::category &cat, const char *message, Args... args)
{
    return deep::log::information(cat, deep::core::format(message, args...));
}

DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger debug(const deep::log::category &cat, const std::string &message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger debug(const deep::log::category &cat, const char *message);
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger debug(const deep::log::category &cat, const char *message, std::size_t size);
template <typename... Args>
DEEPBASE_LOG_VISIBILITY_FUNCTION deep::log::logger debug(const deep::log::category &cat, const char *message, Args... args)
{
    return deep::log::debug(cat, deep::core::format(message, args...));
}

DEEPBASE_VERSIONNAMESPACE_END
} /* log */
} /* deep */

#endif /* DEEP_LOG_WRITER_HPP_INCLUDED */
