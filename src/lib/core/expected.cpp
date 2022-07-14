#include "deep/core/expected.hpp"

const char *deep::core::bad_expected_access<void>::what() const noexcept
{
    return "Bad expected access";
}

deep::core::bad_expected_access<void>::bad_expected_access() noexcept = default;
deep::core::bad_expected_access<void>::bad_expected_access(deep::core::bad_expected_access<void> &&) = default;
deep::core::bad_expected_access<void>::bad_expected_access(const deep::core::bad_expected_access<void> &) = default;

/*
* Ver https://bugs.llvm.org/show_bug.cgi?id=46979#c1
*/
deep::core::bad_expected_access<void>::bad_expected_access::~bad_expected_access() = default;

deep::core::bad_expected_access<void> &deep::core::bad_expected_access<void>::operator=(deep::core::bad_expected_access<void> &&) = default;
deep::core::bad_expected_access<void> &deep::core::bad_expected_access<void>::operator=(const deep::core::bad_expected_access<void> &) = default;
