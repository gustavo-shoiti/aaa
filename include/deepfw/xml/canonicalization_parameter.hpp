#ifndef __DEEP_XML_CANONICALIZATION_ARGUMENTS_HPP_INCLUDED
#define __DEEP_XML_CANONICALIZATION_ARGUMENTS_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/pimpl.hpp"

#include <vector>
#include <string>
#include <map>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN

class DEEP_XMLLIBRARY_PUBLIC canonicalization_parameter
{
    DEEPFW_DECLARE_PIMPL(canonicalization_parameter)

public:
    enum class type {
        with_comments
    };

    explicit canonicalization_parameter(type parameter, const std::map<std::string, std::string> &arguments = {});
    canonicalization_parameter(const canonicalization_parameter &other);
    canonicalization_parameter(canonicalization_parameter &&other);
    ~canonicalization_parameter();

    void add_argument(const std::string &key, const std::string &value);
    std::string get_value(const std::string &key);

    bool has_argument(const std::string &key) const;
    type get_type() const;

    canonicalization_parameter& operator=(const canonicalization_parameter &other);
    canonicalization_parameter& operator=(canonicalization_parameter &&other);
};

typedef std::vector<canonicalization_parameter> canonicalization_parameter_list;

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* __DEEP_XML_CANONICALIZATION_ARGUMENTS_HPP_INCLUDED */
