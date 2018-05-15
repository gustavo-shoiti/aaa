#include "deepfw/redis/reply.hpp"
#include "deepfw/redis/result_status_code/reply.hpp"

#include "deepfw/redis/detail/reply_data.hpp"

#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/utility.hpp"

namespace  {

deepfw::core::result_status generate_bug_for_reply(const std::string &description)
{
    deepfw::core::result_status rs;

    rs = deepfw::redis::result_status_code::reply::erro_interno;
    rs.set_argument("BUG_FOUND", description);

    return rs;
}

std::string reply_type_to_string(int type)
{
    switch(type) {
    case REDIS_REPLY_ARRAY:
        return "array";
    case REDIS_REPLY_ERROR:
        return "error";
    case REDIS_REPLY_INTEGER:
        return "integer";
    case REDIS_REPLY_NIL:
        return "nil";
    case REDIS_REPLY_STATUS:
        return "status";
    case REDIS_REPLY_STRING:
        return "string";
    }

    return "O tipo " + deepfw::core::integral_to_string(deepfw::core::adjust_integral<unsigned int>(type)) + " não identificado";
}

deepfw::redis::key::integer::type c_string_to_integral(const char *str, std::size_t length, deepfw::core::result_status &rs)
{
    std::size_t start = 0;

    const char * str_end = str + (length - 1);

    while((str[start] == ' ' || str[start] == '0') && str != str_end)
        ++start;

    char * end;

    std::int64_t value = std::strtoll(str + start, &end, 10);

    if(str_end != (end - 1)) {
        rs = generate_bug_for_reply("Nao foi possível converter o valor '" + std::string(str, length) + "' ");
        return {};
    }

    return value;
}

}

DEEPFW_DEFINE_PIMPL(deepfw::redis::reply, deepfw::redis::detail::reply_data)

deepfw::redis::reply::reply(const reply &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deepfw::redis::reply::reply(deepfw::redis::reply &&other)
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deepfw::redis::reply::reply()
{
}

deepfw::redis::reply::~reply()
{
    deepfw::core::pimpl::destruct_data(this);
}

std::string deepfw::redis::reply::get_value(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);

    if(d.reply_ == nullptr) {
        rs = generate_bug_for_reply("Objeto reply não foi construido corretamente");
        return {};
    }

    if(d.reply_->type != REDIS_REPLY_ERROR &&
       d.reply_->type != REDIS_REPLY_STATUS &&
       d.reply_->type != REDIS_REPLY_STRING) {
        rs = deepfw::redis::result_status_code::reply::tipo_invalido;
        rs.set_argument("reply-type", reply_type_to_string(d.reply_->type));
        return {};
    }

    return std::string{d.reply_->str, deepfw::core::adjust_integral<std::string::size_type>(d.reply_->len)};
}

deepfw::redis::key::integer::type deepfw::redis::reply::get_integer(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);

    if(d.reply_ == nullptr) {
        rs = generate_bug_for_reply("Objeto reply não foi construido corretamente");
        return {};
    }

    if(d.reply_->type != REDIS_REPLY_INTEGER) {
        rs = deepfw::redis::result_status_code::reply::tipo_invalido;
        rs.set_argument("reply-type", reply_type_to_string(d.reply_->type));
        return {};
    }

    return d.reply_->integer;
}

deepfw::redis::key::integer::type deepfw::redis::reply::get_value_as_integer(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);

    if(d.reply_ == nullptr) {
        rs = generate_bug_for_reply("Objeto reply não foi construido corretamente");
        return {};
    }

    return c_string_to_integral(d.reply_->str, deepfw::core::adjust_integral<std::size_t>(d.reply_->len), rs);
}

deepfw::core::byte_array deepfw::redis::reply::get_value_as_byte_array(deepfw::core::result_status &rs) const
{
    DEEPFW_D(this);

    if(d.reply_ == nullptr) {
        rs = generate_bug_for_reply("Objeto reply não foi construido corretamente");
        return {};
    }

    return deepfw::core::byte_array {
        d.reply_->str,
        d.reply_->str + d.reply_->len
    };
}

std::vector<deepfw::redis::reply> deepfw::redis::reply::get_array_of_reply() const
{
     DEEPFW_D(this);

     std::vector<deepfw::redis::reply> value;

     for(auto it : d.elements_) {
         deepfw::redis::reply r;
         deepfw::core::pimpl::construct_data(&r, std::move(it.ptr_));
         value.push_back(r);
     }

     return value;
}
