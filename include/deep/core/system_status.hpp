#ifndef DEEP_CORE_SYSTEMSTATUS_HPP_INCLUDED
#define DEEP_CORE_SYSTEMSTATUS_HPP_INCLUDED

#include "deep/core/type_traits.hpp"

#include <cstdint>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_CLASS system_status
{
public:
    using identifier_type   = const void *;
    using category_type     = std::uint8_t;
    using flags_type        = std::uint8_t;
    using code_type         = std::uint16_t;
    using system_error_type = std::int32_t;

    enum class flag : flags_type
    {
        system_error,
        bug
    };

    system_status();
    system_status(const system_status &other);
    ~system_status();

    system_status &operator=(const system_status &);

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    static typename std::enable_if<
                        std::is_base_of<system_status, T>::value,
                        bool
                    >::type
    is_available_for(const system_status &ss)
    {
        return ss.identifier_ != nullptr && ss.identifier_ == T::get_identifier();
    }

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE
    static typename std::enable_if<
                        std::is_base_of<deep::core::system_status, T>::value,
                        const T &
                    >::type
    provide_for(const system_status &ss)
    {
        return static_cast<const T &>(ss);
    }

    void assign(const system_status &ss);
    void reset();

    bool has_error() const;
    category_type get_category() const;
    flags_type get_flags() const;
    code_type get_code() const;
    system_error_type get_system_error_code() const;
    const char * get_system_error_message() const;

    // flags
    bool has_system_error_flag() const;
    bool has_bug_flag() const;

protected:
    identifier_type identifier_;

    void assign_impl(category_type category,
                     code_type code,
                     system_error_type system_error);

    template <typename Category, typename AvailableCategories>
    using is_available_to_assign = std::conditional_t<
                                       std::is_enum<Category>::value &&
                                       std::is_same<std::uint16_t, typename std::underlying_type<Category>::type>::value &&
                                       deep::core::is_available<Category, AvailableCategories>::value,
                                       std::true_type,
                                       std::false_type
                                   >;

private:
    category_type category_;
    flags_type flags_;
    code_type code_;
    system_error_type system_error_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_SYSTEMSTATUS_HPP_INCLUDED */
