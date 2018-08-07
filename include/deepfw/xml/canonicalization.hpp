#ifndef DEEP_XML_CANONICALIZATION_HPP_INCLUDED
#define DEEP_XML_CANONICALIZATION_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

#include "deepfw/core/byte_array.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/pimpl.hpp"

#include <vector>
#include <string>

namespace deep {
namespace xml {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace canonicalization_parameters {

class DEEP_XMLLIBRARY_PUBLIC version_1_0
{
public:
    version_1_0();
    version_1_0(version_1_0 &&other) noexcept;
    version_1_0(const version_1_0 &other);
    ~version_1_0();

    void set_with_comments(bool c) noexcept;
    bool get_with_comments() const noexcept;

    version_1_0 &operator=(version_1_0 &&other) noexcept;
    version_1_0 &operator=(const version_1_0 &other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

class DEEP_XMLLIBRARY_PUBLIC version_1_0_exclusive
{
public:
    version_1_0_exclusive();
    version_1_0_exclusive(version_1_0_exclusive &&other);
    version_1_0_exclusive(const version_1_0_exclusive &other);
    ~version_1_0_exclusive();

    void set_with_comments(bool c) noexcept;
    bool get_with_comments() const noexcept;

    void set_inclusive_namespace_prefixes(const std::vector<std::string> &prefixes);
    std::vector<std::string> get_inclusive_namespace_prefixes() const;

    version_1_0_exclusive &operator=(version_1_0_exclusive &&other);
    version_1_0_exclusive &operator=(const version_1_0_exclusive &other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

class DEEP_XMLLIBRARY_PUBLIC version_1_1
{
public:
    version_1_1();
    version_1_1(version_1_1 &&other) noexcept;
    version_1_1(const version_1_1 &other);
    ~version_1_1();

    void set_with_comments(bool c) noexcept;
    bool get_with_comments() const noexcept;

    version_1_1 &operator=(version_1_1 &&other) noexcept;
    version_1_1 &operator=(const version_1_1 &other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

} /* canonicalization_parameters */

DEEP_XMLLIBRARY_PUBLIC deepfw::core::byte_array canonicalize(const deepfw::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_0 &params, deepfw::core::result_status &rs);
DEEP_XMLLIBRARY_PUBLIC deepfw::core::byte_array canonicalize(const deepfw::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_0_exclusive &params, deepfw::core::result_status &rs);
DEEP_XMLLIBRARY_PUBLIC deepfw::core::byte_array canonicalize(const deepfw::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_1 &params, deepfw::core::result_status &rs);

DEEPFW_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_CANONICALIZATION_HPP_INCLUDED */
