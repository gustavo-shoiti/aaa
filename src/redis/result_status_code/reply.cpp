#include "deepfw/redis/result_status_code/reply.hpp"

namespace  {

class redis_reply_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severiry, int value) const override;
};

}

const deepfw::core::result_category &deepfw::redis::result_status_code::get_result_enum_category(deepfw::redis::result_status_code::reply) noexcept
{
    static redis_reply_impl cat;
    return cat;
}

const char *redis_reply_impl::get_name() const noexcept
{
    return "redis-erro-resposta";
}

std::string redis_reply_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deepfw::redis::result_status_code::reply>(value)) {
    case deepfw::redis::result_status_code::reply::erro_ao_obter_valor:
        return "Erro ao obter um valor";
    case deepfw::redis::result_status_code::reply::erro_ao_inserir_valor:
        return "Erro ao inserir um valor";
    case deepfw::redis::result_status_code::reply::erro_ao_remover_valor:
        return "Erro remover um valor";
    case deepfw::redis::result_status_code::reply::out_of_range:
        return "Acesso inválido a uma lista";
    case deepfw::redis::result_status_code::reply::objeto_invalido:
        return "Foi retornado um objeto nulo de resposta";
    case deepfw::redis::result_status_code::reply::tipo_invalido:
        return "O tipo da resposta não corresponde com o solicitado";
    case deepfw::redis::result_status_code::reply::erro_interno:
        return "Ocorreu um erro interno";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
