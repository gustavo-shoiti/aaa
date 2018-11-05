#ifndef DEEP_ARCHIVE_ENTRY_HPP_INCLUDED
#define DEEP_ARCHIVE_ENTRY_HPP_INCLUDED

#include "deep/archive/config.hpp"

#include "deep/core/flags.hpp"
#include "deep/core/datetime.hpp"
#include "deep/core/pimpl.hpp"

#include <string>

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

enum class DEEPBASE_ARCHIVE_VISIBILITY_ENUM entry_type : int {
    regular_file,
    directory
};

enum class DEEPBASE_ARCHIVE_VISIBILITY_ENUM entry_permission : unsigned int {
    others_execute = 0x0001,
    others_write   = 0x0002,
    others_read    = 0x0004,
    group_execute  = 0x0008,
    group_write    = 0x0010,
    group_read     = 0x0020,
    owner_execute  = 0x0040,
    owner_write    = 0x0080,
    owner_read     = 0x0100
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

template <>
struct is_flag<deep::archive::entry_permission> : std::true_type {};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class writer;

class DEEPBASE_ARCHIVE_VISIBILITY_CLASS entry
{
public:
    entry();
    entry(const entry &other);
    ~entry();

    void swap(entry &other) noexcept;

    std::string get_name() const;
    void set_name(const std::string &name);

    std::size_t get_size() const;
    void set_size(std::size_t s);

    deep::archive::entry_type get_type() const;
    void set_type(deep::archive::entry_type t);

    deep::core::flags<deep::archive::entry_permission> get_permissions() const;
    void set_permissions(deep::core::flags<deep::archive::entry_permission> permissions);

    deep::core::datetime get_access_time() const;
    void set_access_time(const deep::core::datetime &time);

    deep::core::datetime get_creation_time() const;
    void set_creation_time(const deep::core::datetime &time);

    deep::core::datetime get_property_change_time() const;
    void set_property_change_time(const deep::core::datetime &time);

    deep::core::datetime get_modification_time() const;
    void set_modification_time(const deep::core::datetime &time);

    long long get_user_id() const;
    void set_user_id(long long id);

    long long get_group_id() const;
    void set_group_id(long long group_id);

    entry &operator=(const entry &other);

private:
    friend deep::archive::writer;

    struct data;
    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

namespace std {

inline void swap(deep::archive::entry &a, deep::archive::entry &b) noexcept(noexcept(a.swap(b))) {
    a.swap(b);
}

} /* std */

#endif /* DEEP_ARCHIVE_ENTRY_HPP_INCLUDED */
