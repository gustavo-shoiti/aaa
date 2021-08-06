#ifndef DEEP_POSIX_ANCILLARYMESSAGE_HPP_INCLUDED
#define DEEP_POSIX_ANCILLARYMESSAGE_HPP_INCLUDED

#include "deep/posix/config.h"
#include "deep/posix/error_code.hpp"
#include "deep/posix/descriptor.hpp"

#include "deep/core/pimpl.hpp"
#include "deep/core/vector.hpp"
#include "deep/core/expected.hpp"
#include "deep/core/error.hpp"

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class ancillary_message;

class DEEPBASE_POSIX_VISIBILITY_CLASS control_message
{
public:
    struct pimpl_allocator_type;

    enum class level {
        socket,
        scm_credentials
    };

    enum class type {
        scm_rights
    };

    control_message(control_message &&other) noexcept;
    ~control_message();

    control_message &operator=(control_message &&);

    void swap(control_message &other) noexcept;

    void set_level(level level);
    level get_level() const;

    void set_type(type type);
    type get_type() const;

    const unsigned char * get_data() const;
    std::size_t get_data_size();

private:
    control_message();

    friend ancillary_message;

    deep::core::pimpl::storage<control_message> impl_;
};

class DEEPBASE_POSIX_VISIBILITY_CLASS ancillary_message_ref
{
public:
    struct pimpl_allocator_type;

    ancillary_message_ref(const ancillary_message_ref &other);
    ancillary_message_ref(ancillary_message_ref &&other) noexcept;
    ~ancillary_message_ref();

    ancillary_message_ref &operator=(const ancillary_message_ref &other);
    ancillary_message_ref &operator=(ancillary_message_ref &&other) noexcept;

    void swap(ancillary_message_ref &other);

private:
    ancillary_message_ref();

    friend ancillary_message;

    deep::core::pimpl::storage<ancillary_message_ref> impl_;
};

class DEEPBASE_POSIX_VISIBILITY_CLASS ancillary_message
{
public:
    struct pimpl_allocator_type;

    ancillary_message();
    ancillary_message(ancillary_message &&other) noexcept;
    ~ancillary_message();

    ancillary_message &operator=(ancillary_message &&);

    void swap(ancillary_message &other) noexcept;

    bool is_empty() const;

    void * create_new_buffer(std::size_t size);
    void replace_control_buffer(std::size_t size);

    ancillary_message_ref prepare_data_ref();

    deep::core::expected<control_message, deep::core::error> get_first_control_message();
    deep::core::expected<control_message, deep::core::error> get_next_control_message(control_message &message);

    deep::core::vector<control_message> get_control_messages();

private:
    deep::core::pimpl::storage<ancillary_message> impl_;
};

DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<::ssize_t, deep::posix::error_code> send_message(const descriptor &descriptor, const ancillary_message_ref &message);
DEEPBASE_POSIX_VISIBILITY_FUNCTION deep::core::expected<::ssize_t, deep::posix::error_code> receive_message(const descriptor &descriptor, ancillary_message &message);

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */


#endif /* DEEP_POSIX_ANCILLARYMESSAGE_HPP_INCLUDED */
