#include "deepfw/core/system_result_code.hpp"

#include <sstream>

namespace {

class system_result_category final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severity, int value) const override;
};

}

deepfw::core::result_status deepfw::core::get_system_result_from_errno(int e)
{
    switch(e) {
    case EAFNOSUPPORT:
        return deepfw::core::system_result_code::address_family_not_supported;

    case EADDRINUSE:
        return deepfw::core::system_result_code::address_in_use;

    case EADDRNOTAVAIL:
        return deepfw::core::system_result_code::address_not_available;

    case EISCONN:
        return deepfw::core::system_result_code::already_connected;

    case EBADF:
        return deepfw::core::system_result_code::bad_file_descriptor;

    case EFAULT:
        return deepfw::core::system_result_code::bad_memory_address;

    case EPIPE:
        return deepfw::core::system_result_code::broken_pipe;

    case ECONNABORTED:
        return deepfw::core::system_result_code::connection_aborted;

    case ECONNREFUSED:
        return deepfw::core::system_result_code::connection_refused;

    case ECONNRESET:
        return deepfw::core::system_result_code::connection_reset;

    case EEXIST:
        return deepfw::core::system_result_code::entry_already_exists;

    case EHOSTUNREACH:
        return deepfw::core::system_result_code::host_unreachable;

    case EINTR:
        return deepfw::core::system_result_code::interrupted;

    case EINVAL:
        return deepfw::core::system_result_code::invalid_argument;

    case ENETUNREACH:
        return deepfw::core::system_result_code::network_is_unreachable;

    case ENOTSOCK:
        return deepfw::core::system_result_code::not_a_socket;

    case EALREADY:
        return deepfw::core::system_result_code::operation_already_in_progress;

    case ECANCELED:
        return deepfw::core::system_result_code::operation_canceled;

    case EINPROGRESS:
        return deepfw::core::system_result_code::operation_in_progress;

    case EPERM:
        return deepfw::core::system_result_code::operation_not_permitted;

    case EOPNOTSUPP:
        return deepfw::core::system_result_code::operation_not_supported;

#if EWOULDBLOCK != EAGAIN
    case EWOULDBLOCK:
        return deepfw::core::system_result_code::operation_would_block;
#endif

    case EMSGSIZE:
        return deepfw::core::system_result_code::message_too_long;

    case ENOBUFS:
        return deepfw::core::system_result_code::no_buffer_space_available;

    case ENOSPC:
        return deepfw::core::system_result_code::no_space;

    case ENOENT:
        return deepfw::core::system_result_code::no_such_entry;

    case ENOPROTOOPT:
        return deepfw::core::system_result_code::no_protocol_option;

    case ENOTCONN:
        return deepfw::core::system_result_code::not_connected;

    case ENOMEM:
        return deepfw::core::system_result_code::not_enough_free_memory;

    case ENOPKG:
        return deepfw::core::system_result_code::package_not_installed;

    case EACCES:
        return deepfw::core::system_result_code::permission_denied;

    case EPROTONOSUPPORT:
        return deepfw::core::system_result_code::protocol_not_supported;

    case EAGAIN:
        return deepfw::core::system_result_code::resource_unavailable_try_again;

    case ESOCKTNOSUPPORT:
        return deepfw::core::system_result_code::socket_type_not_supported;

    case ETIMEDOUT:
        return deepfw::core::system_result_code::timed_out;

    case EMFILE:
        return deepfw::core::system_result_code::too_many_open_files_in_process;

    case ENFILE:
        return deepfw::core::system_result_code::too_many_open_files_in_system;

    case EPROTOTYPE:
        return deepfw::core::system_result_code::wrong_protocol_type;
    }

}

const deepfw::core::result_category &deepfw::core::get_result_enum_category(deepfw::core::system_result_code) noexcept
{
    static system_result_category cat;
    return cat;
}

/*** system_result_category ***/
const char *system_result_category::get_name() const noexcept
{
    return "system";
}

std::string system_result_category::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deepfw::core::system_result_code>(value)) {
    case deepfw::core::system_result_code::address_family_not_supported:
        return "The specified address family is not supported";

    case deepfw::core::system_result_code::address_in_use:
        return "The specified address is already in use";

    case deepfw::core::system_result_code::address_not_available:
        return "The specified address is not available";

    case deepfw::core::system_result_code::already_connected:
        return "The socket is already connected";

    case deepfw::core::system_result_code::bad_file_descriptor:
        return "Bad file descriptor";

    case deepfw::core::system_result_code::bad_memory_address:
        return "Bad memory address";

    case deepfw::core::system_result_code::broken_pipe:
        return "Broken pipe";

    case deepfw::core::system_result_code::connection_aborted:
        return "Connection aborted";

    case deepfw::core::system_result_code::connection_refused:
        return "Connection refused";

    case deepfw::core::system_result_code::connection_reset:
        return "The connection was reset by remote host";

    case deepfw::core::system_result_code::entry_already_exists:
        return "The entry already exists";

    case deepfw::core::system_result_code::host_unreachable:
        return "No route to host";

    case deepfw::core::system_result_code::interrupted:
        return "An interrupt signal was received";

    case deepfw::core::system_result_code::invalid_argument:
        return "Invalid argument value";

    case deepfw::core::system_result_code::network_is_unreachable:
        return "Network is unreachable";

    case deepfw::core::system_result_code::not_a_socket:
        return "The specified descriptor is not a socket";

    case deepfw::core::system_result_code::operation_already_in_progress:
        return "The operation is already in progress";

    case deepfw::core::system_result_code::operation_canceled:
        return "The operation was canceled";

    case deepfw::core::system_result_code::operation_in_progress:
        return "The operation is now in progress";

    case deepfw::core::system_result_code::operation_not_permitted:
        return "The operation is not permitted (probably because an explicit option must be set)";

    case deepfw::core::system_result_code::operation_not_supported:
        return "Operation not supported";

    case deepfw::core::system_result_code::operation_would_block:
        return "Operation would block";

    case deepfw::core::system_result_code::message_too_long:
        return "Message too long";

    case deepfw::core::system_result_code::no_buffer_space_available:
        return "The system was unable to allocate an internal buffer or the queue for a network interface was full";

    case deepfw::core::system_result_code::no_space:
        return "No space left on device";

    case deepfw::core::system_result_code::no_such_entry:
        return "No such entry";

    case deepfw::core::system_result_code::no_protocol_option:
        return "Unknown, invalid or unsupported protocol option";

    case deepfw::core::system_result_code::not_connected:
        return "The socket is not connected";

    case deepfw::core::system_result_code::not_enough_free_memory:
        return "Insufficient memory is available";

    case deepfw::core::system_result_code::package_not_installed:
        return "Package not installed";

    case deepfw::core::system_result_code::permission_denied:
        return "Permission denied";

    case deepfw::core::system_result_code::protocol_not_supported:
        return "The protocol type or the specified protocol is not supported within this domain";

    case deepfw::core::system_result_code::resource_unavailable_try_again:
        return "Resource temporarily unavailable";

    case deepfw::core::system_result_code::socket_type_not_supported:
        return "Socket type not supported";

    case deepfw::core::system_result_code::timed_out:
        return "The operation has timed out";

    case deepfw::core::system_result_code::too_many_open_files_in_process:
        return "The process limit of open descriptors has been reached";

    case deepfw::core::system_result_code::too_many_open_files_in_system:
        return "The system limit of open descriptors has been reached";

    case deepfw::core::system_result_code::wrong_protocol_type:
        return "Wrong protocol type";
    }

    /* FIXME: use Q_UNREACHABLE equivalent */

    std::stringstream s;
    s << "Unknown result value: " << value;
    return s.str();
}
