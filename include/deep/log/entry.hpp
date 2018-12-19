//#ifndef DEEP_LOG_ENTRY_HPP_INCLUDED
//#define DEEP_LOG_ENTRY_HPP_INCLUDED

//#include "config.hpp"
//#include "category.hpp"

//#include "deep/core/functional.hpp"

//#include <cstring>

//namespace deep {
//namespace log {
//DEEPBASE_VERSIONNAMESPACE_BEGIN

//enum class DEEPBASE_LOG_VISIBILITY_ENUM priority : int
//{
//    critical = 2,
//    error,
//    warning,
//    information = 6,
//    debug
//};

//template <typename T>
//struct argument_value_converter;

//template <>
//struct argument_value_converter<deep::log::priority>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, const deep::log::priority &priority)
//    {
//        if (buffer_size > 1) {
//            switch (priority) {
//            case deep::log::priority::critical:
//                std::strcpy(buffer, "2");
//                break;

//            case deep::log::priority::error:
//                std::strcpy(buffer, "3");
//                break;

//            case deep::log::priority::warning:
//                std::strcpy(buffer, "4");
//                break;

//            case deep::log::priority::information:
//                std::strcpy(buffer, "6");
//                break;

//            case deep::log::priority::debug:
//                std::strcpy(buffer, "7");
//            }
//        }

//        return 1;
//    }
//};

//template <>
//struct argument_value_converter<std::string>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, const std::string &str)
//    {
//        if (str.size() < buffer_size)
//            std::strcpy(buffer, str.c_str());

//        return str.length();
//    }
//};

//template <>
//struct argument_value_converter<const char *>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, const char *str)
//    {
//        if (std::strlen(str) < buffer_size)
//            std::strcpy(buffer, str);

//        return std::strlen(str);
//    }
//};

//template <>
//struct argument_value_converter<char *>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, char *str)
//    {
//        if (std::strlen(str) < buffer_size)
//            std::strcpy(buffer, str);

//        return std::strlen(str);
//    }
//};

//template <>
//struct argument_value_converter<char>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, char value)
//    {
//        std::size_t size = std::strlen(buffer);
//        if (size + 1 < buffer_size)
//            buffer[size] = value;

//        return 1;
//    }
//};

//template <>
//struct argument_value_converter<signed char>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, signed char value)
//    {
//        std::size_t size = std::strlen(buffer);
//        if (size + 1 < buffer_size)
//            buffer[size] = value;

//        return 1;
//    }
//};

//template <>
//struct argument_value_converter<unsigned char>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, unsigned char value)
//    {
//        std::size_t size = std::strlen(buffer);
//        if (size + 1 < buffer_size) {
//            buffer[size] = static_cast<char>(value);
//        }

//        return 1;
//    }
//};

//template <>
//struct argument_value_converter<int>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, int value)
//    {
//        std::string tmp = std::to_string(value);
//        if (tmp.size() < buffer_size)
//            std::strcpy(buffer, tmp.c_str());

//        return tmp.size();
//    }
//};

//template <>
//struct argument_value_converter<unsigned int>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, unsigned int value)
//    {
//        std::string tmp = std::to_string(value);
//        if (tmp.size() < buffer_size)
//            std::strcpy(buffer, tmp.c_str());

//        return tmp.size();
//    }
//};

//template <>
//struct argument_value_converter<long int>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, long int value)
//    {
//        std::string tmp = std::to_string(value);
//        if (tmp.size() < buffer_size)
//            std::strcpy(buffer, tmp.c_str());

//        return tmp.size();
//    }
//};

//template <>
//struct argument_value_converter<unsigned long int>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, unsigned long int value)
//    {
//        std::string tmp = std::to_string(value);
//        if (tmp.size() < buffer_size)
//            std::strcpy(buffer, tmp.c_str());

//        return tmp.size();
//    }
//};

//template <>
//struct argument_value_converter<long long int>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, long long int value)
//    {
//        std::string tmp = std::to_string(value);
//        if (tmp.size() < buffer_size)
//            std::strcpy(buffer, tmp.c_str());

//        return tmp.size();
//    }
//};

//template <>
//struct argument_value_converter<unsigned long long int>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, unsigned long long int value)
//    {
//        std::string tmp = std::to_string(value);
//        if (tmp.size() < buffer_size)
//            std::strcpy(buffer, tmp.c_str());

//        return tmp.size();
//    }
//};

//template <>
//struct argument_value_converter<float>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, float value)
//    {
//        std::string tmp = std::to_string(value);
//        if (tmp.size() < buffer_size)
//            std::strcpy(buffer, tmp.c_str());

//        return tmp.size();
//    }
//};

//template <>
//struct argument_value_converter<double>
//{
//    static std::size_t get_string(char *buffer, std::size_t buffer_size, double value)
//    {
//        std::string tmp = std::to_string(value);
//        if (tmp.size() < buffer_size)
//            std::strcpy(buffer, tmp.c_str());

//        return tmp.size();
//    }
//};

//namespace detail {

//struct DEEPBASE_LOG_VISIBILITY_CLASS argument_base
//{
//    virtual ~argument_base();

//    virtual const char *get_name() const = 0;
//    virtual std::size_t get_value_as_string(char *buffer, std::size_t buffer_size) const = 0;
//};

//template <typename T>
//struct DEEPBASE_LOG_VISIBILITY_TEMPLATECLASS argument final : public deep::log::detail::argument_base
//{
//    argument(const char *n, T &&v) : name_(n), value_(std::move(v)) {}
//    argument(const char *n, const T &v) : name_(n), value_(v) {}

//    const char *name_;
//    T value_;

//    const char *get_name() const override
//    {
//        return this->name_;
//    }

//    std::size_t get_value_as_string(char *buffer, std::size_t buffer_size) const override
//    {
//        return argument_value_converter<T>::get_string(buffer, buffer_size, this->value_);
//    }
//};

//} /* detail */

//class DEEPBASE_LOG_VISIBILITY_CLASS entry
//{
//    template <typename T>
//    auto make_argument(const char *m, T &&v)
//    {
//        return deep::log::detail::argument<std::decay_t<T>>(m, std::forward<T>(v));
//    }

//    template <typename... T>
//    bool call_write(deep::log::detail::argument<T> &&... a)
//    {
//        deep::log::detail::argument_base *args[] = { &a... };
//        return this->send(args, sizeof... (T));
//    }

//    template <typename... Args, std::size_t... ArgIndex>
//    bool prepare_to_write(std::index_sequence<ArgIndex...>, std::tuple<Args...> tup)
//    {
//        return call_write(make_argument(std::get<ArgIndex * 2>(tup), std::get<(ArgIndex * 2) + 1>(tup))...);
//    }

//public:
//    entry();
//    entry(const entry &other);
//    entry(entry &&other);
//    ~entry();

//    bool test_is_enabled(const deep::log::category &categoria)
//    {
//        switch (priority_[0]) {
//        case '2': return categoria.is_critical_enabled();
//        case '3': return categoria.is_error_enabled();
//        case '4': return categoria.is_warning_enabled();
//        case '7': return categoria.is_debug_enabled();
//        default: return false;
//        }
//    }

//    template <typename... Args>
//    /* static */ bool write(const deep::log::category &categoria, deep::log::priority prioridade, const char* mensagem, Args &&... a)
//    {
//        this->message_ = mensagem;
//        deep::log::argument_value_converter<deep::log::priority>::get_string(this->priority_, 2, prioridade);

//        if (!this->test_is_enabled(categoria))
//            return false;

//        static_assert((sizeof...(Args) % 2) == 0, "Quantidade de argumentos invalida.");

//        auto is = std::make_index_sequence<(sizeof... (Args) / 2)>{};

//        return prepare_to_write(is, std::forward_as_tuple(std::forward<Args>(a)...));
//    }

//    entry &operator=(const entry &other);
//    entry &operator=(entry &&other);

//private:
//    const char *message_;
//    char priority_[2]{};

//    bool send(deep::log::detail::argument_base **args, std::size_t size);
//};

//DEEPBASE_VERSIONNAMESPACE_END
//} /* log */
//} /* deep*/

//#endif /* DEEP_LOG_ENTRY_HPP_INCLUDED */
