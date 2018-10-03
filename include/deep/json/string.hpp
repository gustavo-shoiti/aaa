#ifndef DEEP_JSON_STRING_HPP_INCLUDED
#define DEEP_JSON_STRING_HPP_INCLUDED

#include "deep/json/config.hpp"
#include "deep/core/pimpl.hpp"

#include <string>
#include <cstring>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_JSON_VISIBILITY_CLASS string
{
public:
    string();
    string(string &&other);
    string(const string &other);
    string(const char* str);
    string(const std::string &str);
    ~string();

    const char* data() const;

    unsigned long int length() const;

    std::string to_std_string() const { return std::string(data(), length()); }

    template <std::size_t N>
    bool operator==(const char (&other)[N])
    {
        return !(std::strncmp(this->data(), other, N));
    }

    template <std::size_t N>
    bool operator!=(const char (&other)[N])
    {
        return (std::strncmp(this->data(), other, N));
    }

    bool operator==(const std::string &other);
    bool operator!=(const std::string &other);

    bool operator==(const string &other);
    bool operator!=(const string &other);

    string& operator=(const string &other);
    string& operator=(string &&other);

private:
    struct data_t;
    deep::core::pimpl::container<data_t> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_STRING_HPP_INCLUDED */
