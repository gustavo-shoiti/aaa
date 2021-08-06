#include "deep/posix/ancillary_message.hpp"
#include "deep/posix/descriptor_p.hpp"

#include "deep/core/propagate_const.hpp"
#include "deep/core/byte_array.hpp"

#include <sys/socket.h>

#include <iostream>

namespace {

struct ancillary_message_data
{
    ancillary_message_data()
    {
    }

    ancillary_message_data(ancillary_message_data &&other)
        : iovec_(std::move(other.iovec_)),
          control_buffer_(std::move(other.control_buffer_))
    {
        this->msghdr_.msg_flags = other.msghdr_.msg_flags;

        if (this->msghdr_.msg_name != nullptr)
            std::memcpy(this->msghdr_.msg_name, other.msghdr_.msg_name, other.msghdr_.msg_namelen);
    }

    ~ancillary_message_data()
    {
    }

    ::msghdr * prepare_data() {
        if (this->iovec_.root_.get_size() != this->iovec_.buffer_.get_size())
            deep::core::show_message_and_exit("BUG FOUND! [ancillary_message_data] O tamanho do 'vector' é diferente do esperado", 1);

        std::size_t size = this->iovec_.root_.get_size();

        for (std::size_t x = 0; x < size; ++x) {
            this->iovec_.root_[x].iov_base = this->iovec_.buffer_[x].data();
            this->iovec_.root_[x].iov_len = this->iovec_.buffer_[x].size();
        }

        this->msghdr_.msg_iov = this->iovec_.root_.get_data();
        this->msghdr_.msg_iovlen = this->iovec_.root_.get_size();
        this->msghdr_.msg_control = this->control_buffer_.get_data();
        this->msghdr_.msg_controllen = this->control_buffer_.get_capacity();

        return std::addressof(msghdr_);
    }

    void * create_new_buffer(std::size_t size) {
        if (size == 0)
            return nullptr;

        this->iovec_.root_.append(::iovec{nullptr, 0});
        this->iovec_.buffer_.append(deep::core::byte_array(size, 0));

        return reinterpret_cast<void *>(this->iovec_.buffer_[this->iovec_.buffer_.get_size() - 1].data());
    }

    void replace_control_buffer(std::size_t size) {
        this->control_buffer_.clear();
        this->control_buffer_.reserve(size);
    }

    struct iovec_buffer {
        deep::core::vector<::iovec> root_;
        deep::core::vector<deep::core::byte_array> buffer_;
    };

    iovec_buffer iovec_;
    deep::core::vector<std::uint8_t> control_buffer_;

    ::msghdr msghdr_;
};

int get_level_from_enum(deep::posix::control_message::level level)
{
    switch (level) {
    case deep::posix::control_message::level::socket:
        return SOL_SOCKET;

    case deep::posix::control_message::level::scm_credentials:
        return SCM_CREDENTIALS;
    }

    deep::core::show_message_and_exit("O valor do tipo 'deep::posix::control_message::level' está inválido", 1);
}

deep::posix::control_message::level get_level_from_integer(int level)
{
    switch (level) {
    case SOL_SOCKET:
        return deep::posix::control_message::level::socket;

    case SCM_CREDENTIALS:
        return deep::posix::control_message::level::scm_credentials;
    }

    deep::core::show_message_and_exit("O valor do inteiro não é convertível para 'deep::posix::control_message::level'", 1);
}

int get_type_from_enum(deep::posix::control_message::type type)
{
    switch (type) {
    case deep::posix::control_message::type::scm_rights:
        return SCM_RIGHTS;
    }

    deep::core::show_message_and_exit("O valor do tipo 'deep::posix::control_message::type' está inválido", 1);
}

deep::posix::control_message::type get_type_from_integer(int type)
{
    switch (type) {
    case SCM_RIGHTS:
        return deep::posix::control_message::type::scm_rights;
    }

    deep::core::show_message_and_exit("O valor do inteiro não é convertível para 'deep::posix::control_message::type'", 1);
}

}

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::control_message::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<::cmsghdr *>;

    static auto &get_storage(deep::posix::control_message *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::control_message *i) noexcept {
        return i->impl_;
    }
};

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::ancillary_message_ref::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<const ::msghdr *>;

    static auto &get_storage(deep::posix::ancillary_message_ref *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::ancillary_message_ref *i) noexcept {
        return i->impl_;
    }
};

struct DEEPBASE_POSIX_VISIBILITY_HIDDEN deep::posix::ancillary_message::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<ancillary_message_data *>;

    static auto &get_storage(deep::posix::ancillary_message *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::posix::ancillary_message *i) noexcept {
        return i->impl_;
    }
};

deep::posix::control_message::control_message()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::posix::control_message::control_message(control_message &&other) noexcept
    : control_message()
{
    this->swap(other);
}

deep::posix::control_message::~control_message()
{
    auto &d = deep::core::pimpl::get(this);
    d = nullptr;

    deep::core::pimpl::destruct_on(this);
}

deep::posix::control_message &deep::posix::control_message::operator=(control_message &&other)
{
    control_message(std::move(other)).swap(*this);
    return *this;
}

void deep::posix::control_message::swap(control_message &other) noexcept
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

void deep::posix::control_message::set_level(level level)
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        deep::core::show_message_and_exit("deep::posix::control_message::set_level: O objeto está inválido", 1);

    d->cmsg_type = get_level_from_enum(level);
}

deep::posix::control_message::level deep::posix::control_message::get_level() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        deep::core::show_message_and_exit("deep::posix::control_message::get_level: O objeto está inválido", 1);

    return get_level_from_integer(d->cmsg_level);
}

void deep::posix::control_message::set_type(type type)
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        deep::core::show_message_and_exit("deep::posix::control_message::set_type: O objeto está inválido", 1);

    d->cmsg_type = get_type_from_enum(type);
}

deep::posix::control_message::type deep::posix::control_message::get_type() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        deep::core::show_message_and_exit("deep::posix::control_message::get_type: O objeto está inválido", 1);

    return get_type_from_integer(d->cmsg_type);
}

const unsigned char * deep::posix::control_message::get_data() const
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr) {
        //deep::core::show_message_and_exit("deep::posix::control_message::get_data: O objeto está inválido", 1);
        return nullptr;
    }

    return CMSG_DATA(d.get());
}

std::size_t deep::posix::control_message::get_data_size()
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr) {
        //deep::core::show_message_and_exit("deep::posix::control_message::get_data_size: O objeto está inválido", 1);
        return 0;
    }

    constexpr std::size_t header_size = CMSG_SPACE(0);
    if (d->cmsg_len < header_size)
        return 0;

    return d->cmsg_len - header_size;
}

deep::posix::ancillary_message_ref::ancillary_message_ref()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::posix::ancillary_message_ref::ancillary_message_ref(const ancillary_message_ref &other)
    : ancillary_message_ref()
{
    auto &d = deep::core::pimpl::get(this);
    d = deep::core::pimpl::get(&other).get();
}

deep::posix::ancillary_message_ref::ancillary_message_ref(ancillary_message_ref &&other) noexcept
    : ancillary_message_ref()
{
    this->swap(other);
}

deep::posix::ancillary_message_ref::~ancillary_message_ref()
{
    auto &d = deep::core::pimpl::get(this);
    d = nullptr;

    deep::core::pimpl::destruct_on(this);
}

deep::posix::ancillary_message_ref &deep::posix::ancillary_message_ref::operator=(const ancillary_message_ref &other)
{
    auto &d = deep::core::pimpl::get(this);
    d = deep::core::pimpl::get(&other).get();
    return *this;
}

deep::posix::ancillary_message_ref &deep::posix::ancillary_message_ref::operator=(ancillary_message_ref &&other) noexcept
{
    ancillary_message_ref(std::move(other)).swap(*this);
    return *this;
}

void deep::posix::ancillary_message_ref::swap(ancillary_message_ref &other)
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

deep::posix::ancillary_message::ancillary_message()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::posix::ancillary_message::ancillary_message(ancillary_message &&other) noexcept
    : ancillary_message()
{
    this->swap(other);
}

deep::posix::ancillary_message::~ancillary_message()
{
    auto &d = deep::core::pimpl::get(this);
    if (d != nullptr) {
        delete d.get();
        d = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

deep::posix::ancillary_message &deep::posix::ancillary_message::operator=(ancillary_message &&other)
{
    ancillary_message(std::move(other)).swap(*this);
    return *this;
}

void deep::posix::ancillary_message::swap(ancillary_message &other) noexcept
{
    using std::swap;
    swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

bool deep::posix::ancillary_message::is_empty() const
{
    auto &d = deep::core::pimpl::get(this);
    return d == nullptr || d->iovec_.buffer_.is_empty();
}

void * deep::posix::ancillary_message::create_new_buffer(std::size_t size)
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        d = new ancillary_message_data;

    return d->create_new_buffer(size);
}

void deep::posix::ancillary_message::replace_control_buffer(std::size_t size)
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        d = new ancillary_message_data;

    return d->replace_control_buffer(size);
}

deep::posix::ancillary_message_ref deep::posix::ancillary_message::prepare_data_ref()
{
    deep::posix::ancillary_message_ref message_ref;
    auto &message_ref_d = deep::core::pimpl::get(&message_ref);

    auto &d = deep::core::pimpl::get(this);
    if (d != nullptr)
        message_ref_d = d->prepare_data();

    return message_ref;
}

deep::core::expected<deep::posix::control_message, deep::core::error> deep::posix::ancillary_message::get_first_control_message()
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        d = new ancillary_message_data;

    ::msghdr * msg = d->prepare_data();

    control_message message;
    auto &message_d = deep::core::pimpl::get(&message);
    message_d = CMSG_FIRSTHDR(msg);

    /*
    * Autor: Raphael Gozzo
    *
    * Existia um bug [3] que foi corrigido na definição do C++ relacionado à possibilidade de mover o valor de retorno
    * automaticamente. O GCC tentou implementar [4][5] uma correção para o bug do C++ na versão 5.1.0, porém, a
    * implementação possuía um bug [6] que foi corrigido posteriormente [7] na versão 8.1.0.
    *
    * Como consequência disso não é possível retornar um objeto do tipo 'deep::posix::control_message' daqui no GCC < 8.1.0 sem
    * utilizar o 'std::move()'.
    *
    * O problema em sempre retornar utilizando 'std::move()' aqui é que na versão 9.1.0 do GCC [1] foi implementado [2]
    * o warning 'redundant-move' que está sendo emitido em casos que não deveria (este é um deles), então, para manter
    * compatibilidade com várias versões do GCC o 'std::move()' será utilizando somente nas versões anteriores à 8.1.0.
    *
    * [1] -> https://gcc.gnu.org/gcc-9/changes.html
    * [2] -> https://gcc.gnu.org/git/?p=gcc.git;a=commit;h=b5be6d0c166ff1fd3cf90eb846fa24453ee0fc10
    * [3] -> https://wg21.cmeerw.net/cwg/issue1579
    * [4] -> https://gcc.gnu.org/bugzilla/show_bug.cgi?id=58051
    * [5] -> https://gcc.gnu.org/git/?p=gcc.git;a=commit;h=fb682f9458c6cf421e11380f5d8b97393feb0bc0
    * [6] -> https://gcc.gnu.org/bugzilla/show_bug.cgi?id=80452
    * [7] -> https://gcc.gnu.org/git/?p=gcc.git;a=commit;h=4ce8c5dea53d80736b9c0ba6faa7430ed65ed365
    */
#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(8, 1, 0)
    return std::move(message);
#else
    return message;
#endif
}

deep::core::expected<deep::posix::control_message, deep::core::error> deep::posix::ancillary_message::get_next_control_message(control_message &message)
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        d = new ancillary_message_data;

    auto &message_d = deep::core::pimpl::get(&message);

    ::msghdr * msg = d->prepare_data();

    control_message next_message;
    auto &next_message_d = deep::core::pimpl::get(&next_message);
    next_message_d = CMSG_NXTHDR(msg, message_d);

    /*
    * Autor: Raphael Gozzo
    *
    * Existia um bug [3] que foi corrigido na definição do C++ relacionado à possibilidade de mover o valor de retorno
    * automaticamente. O GCC tentou implementar [4][5] uma correção para o bug do C++ na versão 5.1.0, porém, a
    * implementação possuía um bug [6] que foi corrigido posteriormente [7] na versão 8.1.0.
    *
    * Como consequência disso não é possível retornar um objeto do tipo 'deep::posix::control_message' daqui no GCC < 8.1.0 sem
    * utilizar o 'std::move()'.
    *
    * O problema em sempre retornar utilizando 'std::move()' aqui é que na versão 9.1.0 do GCC [1] foi implementado [2]
    * o warning 'redundant-move' que está sendo emitido em casos que não deveria (este é um deles), então, para manter
    * compatibilidade com várias versões do GCC o 'std::move()' será utilizando somente nas versões anteriores à 8.1.0.
    *
    * [1] -> https://gcc.gnu.org/gcc-9/changes.html
    * [2] -> https://gcc.gnu.org/git/?p=gcc.git;a=commit;h=b5be6d0c166ff1fd3cf90eb846fa24453ee0fc10
    * [3] -> https://wg21.cmeerw.net/cwg/issue1579
    * [4] -> https://gcc.gnu.org/bugzilla/show_bug.cgi?id=58051
    * [5] -> https://gcc.gnu.org/git/?p=gcc.git;a=commit;h=fb682f9458c6cf421e11380f5d8b97393feb0bc0
    * [6] -> https://gcc.gnu.org/bugzilla/show_bug.cgi?id=80452
    * [7] -> https://gcc.gnu.org/git/?p=gcc.git;a=commit;h=4ce8c5dea53d80736b9c0ba6faa7430ed65ed365
    */
#if defined(DEEP_COMPILER_GCC) && DEEP_COMPILER_VERSION < DEEP_COMPILER_MAKEVERSION(8, 1, 0)
    return std::move(next_message);
#else
    return next_message;
#endif
}

deep::core::vector<deep::posix::control_message> deep::posix::ancillary_message::get_control_messages()
{
    auto &d = deep::core::pimpl::get(this);
    if (d == nullptr)
        d = new ancillary_message_data;

    ::msghdr * msg = &d->msghdr_;
    deep::core::vector<deep::posix::control_message> control_messages;

    for (::cmsghdr * cmsg = CMSG_FIRSTHDR(msg); cmsg != nullptr; cmsg = CMSG_NXTHDR(msg, cmsg)) {
        control_message message;
        auto &message_d = deep::core::pimpl::get(&message);
        message_d = cmsg;

        control_messages.emplace_back(std::move(message));
    }

    return control_messages;
}

deep::core::expected<::ssize_t, deep::posix::error_code> deep::posix::send_message(const descriptor &descriptor, const ancillary_message_ref &message)
{
    auto &descriptor_d = deep::core::pimpl::get(&descriptor);
    auto &message_d = deep::core::pimpl::get(&message);

    ::ssize_t sent = ::sendmsg(descriptor_d, message_d, 0);
    if (-1 == sent)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return sent;
}

deep::core::expected<::ssize_t, deep::posix::error_code> deep::posix::receive_message(const descriptor &descriptor, ancillary_message &message)
{
    auto &descriptor_d = deep::core::pimpl::get(&descriptor);
    auto &message_d = deep::core::pimpl::get(&message);

    if (message_d == nullptr)
        return 0;

    ::ssize_t received = ::recvmsg(descriptor_d, message_d->prepare_data(), 0);
    if (-1 == received)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return received;
}
