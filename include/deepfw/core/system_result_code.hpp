#ifndef __DEEPFW_CORE_SYSTEM_RESULT_CODE_HPP_INCLUDED
#define __DEEPFW_CORE_SYSTEM_RESULT_CODE_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"
#include "deepfw/core/result_status.hpp"
#include "deepfw/core/result_category.hpp"

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

enum class system_result_code : int {
    address_family_not_supported,
    address_in_use,
    address_not_available,
    already_connected,
    bad_file_descriptor,
    bad_memory_address,
    broken_pipe,
    connection_aborted,
    connection_refused,
    connection_reset,
    entry_already_exists,
    host_unreachable,
    interrupted,
    invalid_argument,
    network_is_unreachable,
    not_a_socket,
    operation_already_in_progress,
    operation_canceled,
    operation_in_progress,
    operation_not_permitted,
    operation_not_supported,
    operation_would_block,
    message_too_long,
    no_buffer_space_available,
    no_space,
    no_such_entry,
    no_protocol_option,
    not_connected,
    not_enough_free_memory,
    package_not_installed,
    permission_denied,
    protocol_not_supported,
    resource_unavailable_try_again,
    socket_type_not_supported,
    timed_out,
    too_many_open_files_in_process,
    too_many_open_files_in_system,
    wrong_protocol_type
};

DEEPFW_DECL_EXPORT deepfw::core::result_status get_system_result_from_errno(int e);
DEEPFW_DECL_EXPORT const deepfw::core::result_category &get_result_enum_category(deepfw::core::system_result_code code) noexcept;

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_SYSTEM_RESULT_CODE_HPP_INCLUDED */
