#ifndef DEEP_POSIX_ERRORCODE_HPP_INCLUDED
#define DEEP_POSIX_ERRORCODE_HPP_INCLUDED

#include "deep/posix/config.h"

#include <string>

namespace deep {
namespace posix {
DEEPBASE_VERSIONNAMESPACE_BEGIN

//class DEEPBASE_POSIX_VISIBILITY_CLASS error_code
//{
//public:
//    struct pimpl_allocator_type;
//    using integral_type = int;
//
//    enum value_type
//    {
//        unexpected
//    };
//
//    error_code(value_type value);
//    error_code(integral_type integral);
//    error_code(error_code &&) noexcept;
//    error_code(const error_code &);
//
//    error_code &operator=(error_code &&) noexcept;
//    error_code &operator=(const error_code &);
//
//    void swap(error_code &);
//
//    value_type get_value() const;
//    const char * get_message() const;
//    integral_type get_integral() const;
//
//private:
//    deep::core::pimpl::storage<error_code> impl_;
//};

enum class DEEPBASE_POSIX_VISIBILITY_ENUM error_code
{
    unexpected,

    invalid_value,
    max_open_files_reached,
    device_was_not_mounted,
    no_device_mounted,
    out_of_memory,
    invalid_descriptor,
    bad_address,

    try_again,
    in_progress,
    already_in_progress,

    access_denied,
    address_family_not_supported,
    insufficient_memory_is_available,
    protocol_type_is_not_supported,

    address_is_already_in_use,
    descriptor_is_not_a_socket,
    address_not_available,
    too_many_symbolic_links,
    file_name_too_long,
    no_such_file_or_directory,
    not_a_directory,
    read_only_filesystem,

    operation_not_supported,

    operation_would_block,
    connection_aborted,
    interrupted_system_call,
    protocol_error,
    operation_not_permitted,
    out_of_streams_resources,
    socket_type_not_supported,
    connection_timeout,

    connection_refused,
    already_connected,
    netrwork_is_unreachable,
    invalid_protocol_type,

    connection_reset_by_peer,
    destination_address_required,
    message_too_long,
    endpoint_is_not_connected,
    broken_pipe,

    input_output_error,
    no_space_on_device,
    quota_exceeded,

    device_busy,
    resource_deadlock,
    unavailable_record_locks
};

DEEPBASE_POSIX_VISIBILITY_FUNCTION error_code get_current_error_code();
DEEPBASE_POSIX_VISIBILITY_FUNCTION std::string get_error_code_message(error_code);

DEEPBASE_VERSIONNAMESPACE_END
} /* posix */
} /* deep */

#endif /* DEEP_POSIX_ERRORCODE_HPP_INCLUDED */
