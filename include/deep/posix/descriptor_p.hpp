#ifndef DEEP_POSIX_DESCRIPTOR_P_HPP_INCLUDED
#define DEEP_POSIX_DESCRIPTOR_P_HPP_INCLUDED

#include "deep/posix/descriptor.hpp"

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::descriptor::pimpl_allocator_type
{
    using private_type = int;

    static auto &get_storage(deep::posix::descriptor *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::descriptor *i) noexcept {
        return i->impl_;
    }
};

#endif /* DEEP_POSIX_DESCRIPTOR_P_HPP_INCLUDED */
