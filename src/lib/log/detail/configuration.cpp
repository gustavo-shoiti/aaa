#include "deep/log/detail/configuration.hpp"

namespace {

void parse_fields(std::string &str)
{
    char t = '0';
    for (std::size_t i = str.length() - 1; i > 0; i--) {
        if (str[i] == '.' && t != '*') {
            str.replace(i + 1, str.length() - i, "*");
            return;
        }

        t = str[i];
    }

    str = "*";
}

}

/* static */ deep::log::detail::configuration &deep::log::detail::configuration::get_instance()
{
    static deep::log::detail::configuration config;

    if (config.rules_.empty()) {
        deep::log::rules r;
        r.set_level(deep::log::level::information);
        config.rules_["*"] = r;
    }

    return config;
}

deep::log::detail::configuration::~configuration() = default;

void deep::log::detail::configuration::set(const std::string &name, const deep::log::rules &r)
{
    this->rules_[name] = r;
}

deep::log::rules deep::log::detail::configuration::get_rule(const std::string &name)
{
    auto i = this->rules_.find(name);

    if (i != this->rules_.end())
        return i->second;

    std::string tmp = name;

    do {
        parse_fields(tmp);
        auto i = this->rules_.find(tmp);
        if (i != this->rules_.end())
            return i->second;

    } while (tmp != "*");

    return {};
}

deep::log::detail::configuration::configuration() = default;
