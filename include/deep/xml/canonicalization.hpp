#ifndef DEEP_XML_CANONICALIZATION_HPP_INCLUDED
#define DEEP_XML_CANONICALIZATION_HPP_INCLUDED

#include "deep/xml/config.h"

#include "deep/core/byte_array.hpp"
#include "deep/core/result/stack.hpp"
#include "deep/core/pimpl.hpp"

#include <vector>
#include <string>

namespace deep {
namespace xml {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace canonicalization_parameters {

class DEEPBASE_XML_VISIBILITY_CLASS version_1_0
{
public:
    struct pimpl_allocator_type;

    version_1_0();
    version_1_0(version_1_0 &&other) noexcept;
    version_1_0(const version_1_0 &other);
    ~version_1_0();

    void set_with_comments(bool c) noexcept;
    bool get_with_comments() const noexcept;

    version_1_0 &operator=(version_1_0 &&other) noexcept;
    version_1_0 &operator=(const version_1_0 &other);

    void swap(version_1_0 &other) noexcept;

private:
    deep::core::pimpl::storage<version_1_0> impl_;
};

class DEEPBASE_XML_VISIBILITY_CLASS version_1_0_exclusive
{
public:
    struct pimpl_allocator_type;

    version_1_0_exclusive();
    version_1_0_exclusive(version_1_0_exclusive &&other) noexcept;
    version_1_0_exclusive(const version_1_0_exclusive &other);
    ~version_1_0_exclusive();

    void set_with_comments(bool c) noexcept;
    bool get_with_comments() const noexcept;

    void set_inclusive_namespace_prefixes(const std::vector<std::string> &prefixes);
    std::vector<std::string> get_inclusive_namespace_prefixes() const;

    version_1_0_exclusive &operator=(version_1_0_exclusive &&other) noexcept;
    version_1_0_exclusive &operator=(const version_1_0_exclusive &other);

    void swap(version_1_0_exclusive &other) noexcept;

private:
    deep::core::pimpl::storage<version_1_0_exclusive> impl_;
};

class DEEPBASE_XML_VISIBILITY_CLASS version_1_1
{
public:
    struct pimpl_allocator_type;

    version_1_1();
    version_1_1(version_1_1 &&other) noexcept;
    version_1_1(const version_1_1 &other);
    ~version_1_1();

    void set_with_comments(bool c) noexcept;
    bool get_with_comments() const noexcept;

    version_1_1 &operator=(version_1_1 &&other) noexcept;
    version_1_1 &operator=(const version_1_1 &other);

    void swap(version_1_1 &other) noexcept;

private:
    deep::core::pimpl::storage<version_1_1> impl_;
};

} /* canonicalization_parameters */

DEEPBASE_XML_VISIBILITY_FUNCTION deep::core::byte_array canonicalize(const deep::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_0 &params, deep::core::result::stack &rs);
DEEPBASE_XML_VISIBILITY_FUNCTION deep::core::byte_array canonicalize(const deep::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_0_exclusive &params, deep::core::result::stack &rs);
DEEPBASE_XML_VISIBILITY_FUNCTION deep::core::byte_array canonicalize(const deep::core::byte_array &xml, const deep::xml::canonicalization_parameters::version_1_1 &params, deep::core::result::stack &rs);

DEEPBASE_VERSIONNAMESPACE_END
} /* xml */
} /* deep */

#endif /* DEEP_XML_CANONICALIZATION_HPP_INCLUDED */
