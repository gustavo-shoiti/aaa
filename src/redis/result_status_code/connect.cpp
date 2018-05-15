#include "deepfw/redis/result_status_code/connect.hpp"

namespace  {

class redis_connect_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override;
    std::string get_message(deepfw::core::result_severity severiry, int value) const override;
};

}

const deepfw::core::result_category &deepfw::redis::result_status_code::get_result_enum_category(deepfw::redis::result_status_code::connect) noexcept
{
    static redis_connect_impl cat;
    return cat;
}

const char *redis_connect_impl::get_name() const noexcept
{
    return "redis-erro-conexao";
}

std::string redis_connect_impl::get_message(deepfw::core::result_severity, int value) const
{
    switch(static_cast<deepfw::redis::result_status_code::connect>(value)) {
    case deepfw::redis::result_status_code::connect::erro_ao_conectar:
        return "Não foi possível estabelecer uma conexão com o servidor redis";
    case deepfw::redis::result_status_code::connect::erro_ao_alocar:
        return "Não foi possível alocar memória para estabelecer uma conexão";
    case deepfw::redis::result_status_code::connect::nao_conectado:
        return "Não há uma conexão com o servidor redis";
    }

    /* FIXME: use a Q_UNREACHABLE-like */
    return {};
}
