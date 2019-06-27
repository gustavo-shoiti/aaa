#ifndef DEEP_JSON_MEMBER_HPP_INCLUDED
#define DEEP_JSON_MEMBER_HPP_INCLUDED

#include "deep/json/config.hpp"

#include "deep/core/pimpl.hpp"

#include <string>

namespace deep {
namespace json {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class value;

class DEEPBASE_JSON_VISIBILITY_CLASS member
{
public:
    explicit member(const std::string &name);
    member(member &&other);
    member(const member &other);
    ~member();

    member(const std::string &name, const deep::json::value &val);

    std::string get_name() const;
    void set_name(const std::string &name);

    deep::json::value get_value() const;
    void set_value(const deep::json::value &value);

    member &operator=(const member &other);
    member &operator=(member &&other);

private:
    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* json */
} /* deep */

#endif /* DEEP_JSON_MEMBER_HPP_INCLUDED */
