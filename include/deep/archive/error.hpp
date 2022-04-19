#ifndef DEEP_ARCHIVE_ERROR_HPP_INCLUDED
#define DEEP_ARCHIVE_ERROR_HPP_INCLUDED

#include "deep/archive/config.h"
#include "deep/archive/format.hpp"
#include "deep/archive/filter.hpp"

#include "deep/core/result/stack.hpp"

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class result_category;

namespace result_code {

using inactive_entry_t        = deep::core::result::code<deep::archive::result_category, 1>;
using entry_already_active_t  = deep::core::result::code<deep::archive::result_category, 2>;
using invalid_entry_type_t    = deep::core::result::code<deep::archive::result_category, 3>;
using cannot_allocate_entry_t = deep::core::result::code<deep::archive::result_category, 4>;
using unsupported_format_t    = deep::core::result::code<deep::archive::result_category, 5>;
using unsupported_filter_t    = deep::core::result::code<deep::archive::result_category, 6>;
using device_not_set_t        = deep::core::result::code<deep::archive::result_category, 7>;
using out_of_memory_t         = deep::core::result::code<deep::archive::result_category, 8>;
using generic_error_t         = deep::core::result::code<deep::archive::result_category, 9>;
using archive_not_open_t      = deep::core::result::code<deep::archive::result_category, 10>;

} /* result_code */

class DEEPBASE_ARCHIVE_VISIBILITY_CLASS result_category : public deep::core::result::category
{
public:
    ~result_category() override;

    const char *get_name() const noexcept override;
    const char *get_message(int value) const noexcept override;

    void create(deep::core::result::stack::item &i, deep::archive::result_code::inactive_entry_t) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::entry_already_active_t) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::invalid_entry_type_t) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::cannot_allocate_entry_t) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::unsupported_format_t, deep::archive::format fmt) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::unsupported_filter_t, deep::archive::filter f) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::device_not_set_t) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::out_of_memory_t) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::generic_error_t, int return_value, int error_code, const std::string &message) const;
    void create(deep::core::result::stack::item &i, deep::archive::result_code::archive_not_open_t) const;

    static const result_category &instance();
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

#endif /* DEEP_ARCHIVE_ERROR_HPP_INCLUDED */
