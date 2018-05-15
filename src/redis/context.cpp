#include "deepfw/redis/context.hpp"

#include "deepfw/redis/result_status_code/connect.hpp"
#include "deepfw/redis/result_status_code/reply.hpp"

#include "deepfw/core/utility.hpp"
#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/optional.hpp"

#include "deepfw/redis/detail/reply_data.hpp"

#include <hiredis/hiredis.h>
#include <memory>

namespace  {

struct context_data
{
    context_data(const context_data &other) = delete;
    context_data(context_data &&other) {
        this->context_ = other.context_;
        other.context_ = nullptr;
    }

    context_data(redisContext *&&ctx) : context_{std::move(ctx)} {}
    ~context_data() {
        if(this->context_ != nullptr) {
            redisFree(this->context_);
        }
    }

    redisContext * context_;
};

struct arguments_data
{
    arguments_data() = delete;
    arguments_data(const arguments_data &other) = delete;
    arguments_data(arguments_data &&other) = delete;

    arguments_data(const std::string &cmd, const std::vector<deepfw::redis::argument> &arguments) {
        std::size_t quantidade_de_argumentos = arguments.size() + 1;
        this->ptr_ = new char * [quantidade_de_argumentos];
        this->ptr_[0] = this->allocate_argument(cmd);

        this->size_ = 1;

        for(std::size_t x = 1; x < quantidade_de_argumentos; ++x) {
            this->ptr_[x] = this->allocate_argument(arguments[x - 1]);

            /*
             * foi utilizado um incremento para no final executar o 'delete' somente nos que foram alocados
             * possibilitando que futuramente possa ser adicionado parada no laço, caso ocorra um erro
             * ao alocar os argumentos
            */
            ++this->size_;
        }
    }

    ~arguments_data() {
        for(int x = 0; x < this->size_; ++x)
            delete[] this->ptr_[x];

        delete[] this->ptr_;
    }

    char * allocate_argument(const deepfw::redis::argument &argument) {
        char * tmp = nullptr;
        argument.visit([this, &tmp](const auto &value){ tmp = this->allocate(value); });
        return tmp;
    }

    char * allocate(const std::string &value) {
        char * tmp = new char[value.length() + 1];
        std::memcpy(tmp, value.data(), value.length() + 1);
        return tmp;
    }

    char * allocate(const long long &value) {
        /* FIXME */
        /* não foi possível utilizar a deepfw::core::integral_to_string pelo fato da mesma não aceitar valores signed */
        std::string int_str = std::to_string(value);
        return allocate(int_str);
    }

    char * allocate(const deepfw::core::byte_array &value) {
        char * tmp = new char[value.size() + 1];
        std::memcpy(tmp, reinterpret_cast<const char *>(value.data()), value.size());
        std::memcpy(tmp + value.size(), "\0", 1);
        return tmp;
    }

    int get_size() const {
        return size_;
    }

    operator const char **() {
        return const_cast<const char **>(this->ptr_);
    }

    char ** ptr_;
    int size_ = 0;
};

void obter_erro_na_conexao(redisContext * context, deepfw::core::result_status &rs)
{
    if(context != nullptr && context->err) {
        rs = deepfw::redis::result_status_code::connect::erro_ao_conectar;
        rs.set_argument("redis-error-code", deepfw::core::integral_to_string(deepfw::core::adjust_integral<unsigned int>(context->err)));
        rs.set_argument("redis-error-message", context->errstr);

    } else if(context == nullptr) {
        /* https://github.com/redis/hiredis/blob/master/examples/example.c#L21 */
        rs = deepfw::redis::result_status_code::connect::erro_ao_alocar;
    }
}

timeval milliseconds_duration_to_timeval(const std::chrono::milliseconds &milliseconds)
{
    return {milliseconds.count() / 1000, /* seconds */
           (milliseconds.count() - (milliseconds.count() / 1000)) * 1000}; /* microseconds */
}

}

DEEPFW_DEFINE_PIMPL(deepfw::redis::context, context_data)

deepfw::redis::context::context()
{
}

deepfw::redis::context::context(deepfw::redis::context &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deepfw::redis::context::~context()
{
    deepfw::core::pimpl::destruct_data(this);
}

deepfw::redis::context deepfw::redis::context::connect(const deepfw::redis::tcp_connect &tcp_connect, deepfw::core::result_status &rs)
{
    return deepfw::redis::context::connect(tcp_connect, std::chrono::milliseconds::zero(), rs);
}

deepfw::redis::context deepfw::redis::context::connect(const deepfw::redis::unix_connect &unix_connect, deepfw::core::result_status &rs)
{
    return deepfw::redis::context::connect(unix_connect, std::chrono::milliseconds::zero(), rs);
}

deepfw::redis::context deepfw::redis::context::connect(const deepfw::redis::tcp_connect &tcp_connect, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs)
{
    redisContext * context = nullptr;

    if(std::chrono::milliseconds::zero() != timeout)
        context = redisConnectWithTimeout(tcp_connect.get_host().data(), tcp_connect.get_port(), milliseconds_duration_to_timeval(timeout));
    else
        context = redisConnect(tcp_connect.get_host().data(), tcp_connect.get_port());

    obter_erro_na_conexao(context, rs);
    if(rs.has_failed())
        return {};

    deepfw::redis::context c;
    context_data data{std::move(context)};
    deepfw::core::pimpl::construct_data(&c, std::move(data));

    return c;
}

deepfw::redis::context deepfw::redis::context::connect(const deepfw::redis::unix_connect &unix_connect, const std::chrono::milliseconds &timeout, deepfw::core::result_status &rs)
{
    redisContext * context = nullptr;

    if(std::chrono::milliseconds::zero() != timeout)
        context = redisConnectUnixWithTimeout(unix_connect.get_path().data(), milliseconds_duration_to_timeval(timeout));
    else
        context = redisConnectUnix(unix_connect.get_path().data());

    obter_erro_na_conexao(context, rs);
    if(rs.has_failed())
        return {};

    deepfw::redis::context c;
    context_data data{std::move(context)};
    deepfw::core::pimpl::construct_data(&c, std::move(data));

    return c;
}

deepfw::redis::key::string deepfw::redis::context::create_string(const std::string &key, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);

    if(d.context_ == nullptr)
        rs = deepfw::redis::result_status_code::connect::nao_conectado;

    deepfw::redis::key::string str{*this, key};
    return str;
}

deepfw::redis::key::integer deepfw::redis::context::create_integer(const std::string &key, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);

    if(d.context_ == nullptr)
        rs = deepfw::redis::result_status_code::connect::nao_conectado;

    deepfw::redis::key::integer integer(*this, key);
    return integer;
}

deepfw::redis::key::bytes deepfw::redis::context::create_bytes(const std::string &key, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);

    if(d.context_ == nullptr)
        rs = deepfw::redis::result_status_code::connect::nao_conectado;

    deepfw::redis::key::bytes bytes(*this, key);
    return bytes;
}

DEEPFW_DEFINE_PIMPL(deepfw::redis::reply, deepfw::redis::detail::reply_data)

deepfw::redis::reply deepfw::redis::context::execute(const deepfw::redis::command &cmd, deepfw::core::result_status &rs)
{
    DEEPFW_D(this);

    if(d.context_ == nullptr)
        rs = deepfw::redis::result_status_code::connect::nao_conectado;

    arguments_data internal_arguments(cmd.get_cmd(), cmd.get_arguments());

    redisAppendCommandArgv(d.context_, internal_arguments.get_size(), internal_arguments, nullptr);

    redisReply * redis_reply;
    if(redisGetReply(d.context_, reinterpret_cast<void**>(&redis_reply)) == REDIS_ERR) {
        rs = deepfw::redis::result_status_code::reply::objeto_invalido;
        rs.set_argument("redis-err", deepfw::core::integral_to_string(deepfw::core::adjust_integral<unsigned int>(d.context_->err)));
        rs.set_argument("redis-err-message", d.context_->errstr);
        return {};
    }

    deepfw::redis::reply reply;
    deepfw::core::pimpl::construct_data(&reply, std::move(redis_reply));
    return reply;
}
