#include "deep/posix/error_code.hpp"
#include "deep/core/vector.hpp"

#include <cstring>

//namespace {
//
//struct error_code_data
//{
//    error_code_data()
//        : message_(nullptr),
//          value_(deep::posix::error_code::value_type::unexpected),
//          integral_(-1)
//    {
//    }
//
//    error_code_data(error_code_data &&other) noexcept
//        : message_(other.message_),
//          value_(other.value_),
//          integral_(other.integral_)
//    {
//        other.message_ = nullptr;
//        other.value_ = deep::posix::error_code::value_type::unexpected;
//        other.integral_ = -1;
//    }
//
//    error_code_data(const error_code_data &other) = default;
//    ~error_code_data() = default;
//
//    error_code_data &operator=(error_code_data &&other) noexcept
//    {
//        this->message_ = other.message_;
//        this->value_ = other.value_;
//        this->integral_ = other.integral_;
//        return *this;
//    }
//
//    error_code_data &operator=(const error_code_data &) = default;
//
//    const char * message_;
//    deep::posix::error_code::value_type value_;
//    deep::posix::error_code::integral_type integral_;
//};
//
//}
//
//struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::error_code::pimpl_allocator_type
//{
//
//};


namespace {

/*
 * De acordo com 'https://man7.org/linux/man-pages/man3/strerror.3.html',
 * somente a função 'strerror_r' é 'thread safe', mas pode existir duas
 * versões dessaa função (com assinatura diferentes) como segue:
 *
 * 1 - int strerror_r(int errnum, char *buf, size_t buflen);
 * 2 - char *strerror_r(int errnum, char *buf, size_t buflen);
 *
 * A primeira (XSI-compliant) está disponível desde de que a 'feature test macro'
 * '(_POSIX_C_SOURCE >= 200112L) && !  _GNU_SOURCE' retorne verdadeiro,
 * do contrário, a segunda é a função disponível
*/
#if (_POSIX_C_SOURCE >= 200112L) && !  _GNU_SOURCE
std::string get_errno_message(int errno_value)
{
    const std::size_t size_increment = 64;
    std::size_t size = 0;

    char * buffer = nullptr;
    do {
        size += size_increment;
        char * new_buffer = reinterpret_cast<char *>(::realloc(buffer, sizeof(char) * size));
        if (new_buffer == nullptr) {
            if (buffer != nullptr)
                ::free(buffer);

            return {};
        }

        buffer = new_buffer;
        std::memset(buffer, 0, sizeof(char) * size);

        int written = ::strerror_r(errno_value, buffer, size);

    } while (written == size);

    return std::string(buffer); // ao construir o std::string o strlen(buffer) é pra funcionar
}

#else

std::string get_errno_message(int errno_value)
{
    const std::size_t size_increment = 256;
    std::size_t size = 0;

    const char * to_check = nullptr;
    char * buffer = nullptr;
    do {
        size += size_increment;
        char * new_buffer = reinterpret_cast<char *>(::realloc(buffer, sizeof(char) * size));
        if (new_buffer == nullptr) {
            if (buffer != nullptr)
                ::free(buffer);

            return {};
        }

        buffer = new_buffer;
        std::memset(buffer, 0, sizeof(char) * size);

        to_check = ::strerror_r(errno_value, buffer, size);

    } while (buffer[size-1] != 0);

    if (to_check != buffer) {
        std::free(buffer);
        return std::string(to_check);
    }

    std::string value(buffer); // ao construir o std::string o strlen(buffer) é pra funcionar
    std::free(buffer);

    return value;
}

#endif

struct associated_error
{
    int posix_code_ = 0;
    deep::posix::error_code error_code_ = deep::posix::error_code::unexpected;
};

/*
 * Atenção!!!!
 *
 * Não foi utilizado um std::map apenas por resistência em usar a std
 * (mesmo sendo inevitável em alguns momento), além de haver momentos
 * em que o ideal seria a chave ser o error_code e outros que o ideal
 * seria o posix_code (como mostra as funções abaixo).
 *
 * Tenha o cuidado de adicionar um novo item em 'errors_impl' apenas
 * para o caso do código de erro (error_code e posix_code) não estar
 * inserido ainda, ou seja, não deve ser repetido o posix_code nem o
 * error_code.
 *
 */
const deep::core::vector<associated_error> errors_impl =
{
    {EINVAL, deep::posix::error_code::invalid_value},
    {EMFILE, deep::posix::error_code::max_open_files_reached},
    {ENODEV, deep::posix::error_code::no_device_mounted},
    {ENOMEM, deep::posix::error_code::out_of_memory},
    {EBADF, deep::posix::error_code::invalid_descriptor},
    {EFAULT, deep::posix::error_code::bad_address},

    {EAGAIN, deep::posix::error_code::try_again},
    {EINPROGRESS, deep::posix::error_code::in_progress},
    {EALREADY, deep::posix::error_code::already_in_progress},

    // socket()
    {EACCES, deep::posix::error_code::access_denied},
    {EAFNOSUPPORT, deep::posix::error_code::address_family_not_supported},
    {ENOBUFS, deep::posix::error_code::insufficient_memory_is_available},
    {EPROTONOSUPPORT, deep::posix::error_code::protocol_type_is_not_supported},

    // bind()
    {EADDRINUSE, deep::posix::error_code::address_is_already_in_use},
    {ENOTSOCK, deep::posix::error_code::descriptor_is_not_a_socket},
    {EADDRNOTAVAIL, deep::posix::error_code::address_not_available},
    {ELOOP, deep::posix::error_code::too_many_symbolic_links},
    {ENAMETOOLONG, deep::posix::error_code::file_name_too_long},
    {ENOENT, deep::posix::error_code::no_such_file_or_directory},
    {ENOTDIR, deep::posix::error_code::not_a_directory},
    {EROFS, deep::posix::error_code::read_only_filesystem},

    // listen
    {EOPNOTSUPP, deep::posix::error_code::operation_not_supported},

    // accept
    {EWOULDBLOCK, deep::posix::error_code::operation_would_block},
    {ECONNABORTED, deep::posix::error_code::connection_aborted},
    {EINTR, deep::posix::error_code::interrupted_system_call},
    {EPROTO, deep::posix::error_code::protocol_error},
    {EPERM, deep::posix::error_code::operation_not_permitted},
    {ENOSR, deep::posix::error_code::out_of_streams_resources},
    {ESOCKTNOSUPPORT, deep::posix::error_code::socket_type_not_supported},
    {ETIMEDOUT, deep::posix::error_code::connection_timeout},

    // connect
    {ECONNREFUSED, deep::posix::error_code::connection_refused},
    {EISCONN, deep::posix::error_code::already_connected},
    {ENETUNREACH, deep::posix::error_code::netrwork_is_unreachable},
    {EPROTOTYPE, deep::posix::error_code::invalid_protocol_type},

    // send
    {ECONNRESET, deep::posix::error_code::connection_reset_by_peer},
    {EDESTADDRREQ, deep::posix::error_code::destination_address_required},
    {EMSGSIZE, deep::posix::error_code::message_too_long},
    {ENOTCONN, deep::posix::error_code::endpoint_is_not_connected},
    {EPIPE, deep::posix::error_code::broken_pipe},

    // recv
    // contém os códigos anteriores

    // shutdown
    // contém os códigos anteriores

    // close
    {EIO, deep::posix::error_code::input_output_error},
    {ENOSPC, deep::posix::error_code::no_space_on_device},
    {EDQUOT, deep::posix::error_code::quota_exceeded},

    // setsockopt
    // contém os códigos anteriores

    // fcntl
    {EBUSY, deep::posix::error_code::device_busy},
    {EDEADLK, deep::posix::error_code::resource_deadlock},
    {ENOLCK, deep::posix::error_code::unavailable_record_locks}
};

}

deep::posix::error_code deep::posix::get_current_error_code()
{
    int errno_value = errno;

    for (decltype(auto) e : errors_impl)
        if (e.posix_code_ == errno_value)
            return e.error_code_;

    return deep::posix::error_code::unexpected;
}

std::string deep::posix::get_error_code_message(deep::posix::error_code error_code)
{
    if (error_code == deep::posix::error_code::unexpected)
        return "Valor do posix-error não identificado";

    for (decltype(auto) e : errors_impl)
        if (e.error_code_ == error_code)
            return get_errno_message(e.posix_code_);

    return {};
}
