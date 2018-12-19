#include "deep/log/writer.hpp"
#include "deep/log/initialization.hpp"

namespace {

bool test_is_enabled(deep::log::level level, const deep::log::category &category)
{
    switch (level) {
    case deep::log::level::critical:    return category.is_critical_enabled();
    case deep::log::level::error:       return category.is_error_enabled();
    case deep::log::level::warning:     return category.is_warning_enabled();
    case deep::log::level::information: return category.is_information_enabled();
    case deep::log::level::debug:       return category.is_debug_enabled();

    default:
        return false;
    }
}

}

deep::log::detail::backend_logger::~backend_logger() {}

struct deep::log::logger::data
{
    std::vector<std::unique_ptr<deep::log::detail::backend_logger>> backends_;
    deep::log::category category_;
    deep::log::level level_;
};

deep::log::logger::logger(const deep::log::category &cat, const deep::log::level &level, const char *message, std::size_t size)
{
    this->impl_->category_ = cat;
    this->impl_->level_ = level;

    if (!test_is_enabled(level, cat))
        return;

    for (auto i : deep::log::detail::get_active_backend()) {
        this->impl_->backends_.emplace_back(i->create_log(cat, level, message, size));
    }
}

deep::log::logger::logger() = default;
deep::log::logger::logger(deep::log::logger &&) = default;
deep::log::logger::~logger() = default;

deep::log::logger &deep::log::logger::operator=(deep::log::logger &&) = default;

void deep::log::logger::operator<<(const deep::log::flush &)
{
    for (auto &i : this->impl_->backends_)
        i.get()->finish();
}

void deep::log::logger::add_argument(const char *name, const char *value)
{
    for (auto &i : this->impl_->backends_)
        i.get()->add_argument(name, value);
}

deep::log::logger deep::log::critical(const deep::log::category &cat, const std::string &message)
{
    return deep::log::critical(cat, message.data(), message.size());
}

deep::log::logger deep::log::critical(const deep::log::category &cat, const char *message)
{
    return deep::log::critical(cat, message, strlen(message));
}

deep::log::logger deep::log::critical(const deep::log::category &cat, const char *message, std::size_t size)
{
    return deep::log::logger(cat, deep::log::level::critical, message, size);
}

deep::log::logger deep::log::error(const deep::log::category &cat, const std::string &message)
{
    return deep::log::error(cat, message.data(), message.size());
}

deep::log::logger deep::log::error(const deep::log::category &cat, const char *message)
{
    return deep::log::error(cat, message, strlen(message));
}

deep::log::logger deep::log::error(const deep::log::category &cat, const char *message, std::size_t size)
{
    return deep::log::logger(cat, deep::log::level::error, message, size);
}

deep::log::logger deep::log::warning(const deep::log::category &cat, const std::string &message)
{
    return deep::log::warning(cat, message.data(), message.size());
}

deep::log::logger deep::log::warning(const deep::log::category &cat, const char *message)
{
    return deep::log::warning(cat, message, strlen(message));
}

deep::log::logger deep::log::warning(const deep::log::category &cat, const char *message, std::size_t size)
{
    return deep::log::logger(cat, deep::log::level::warning, message, size);
}

deep::log::logger deep::log::information(const deep::log::category &cat, const std::string &message)
{
    return deep::log::information(cat, message.data(), message.size());
}

deep::log::logger deep::log::information(const deep::log::category &cat, const char *message)
{
    return deep::log::information(cat, message, strlen(message));
}

deep::log::logger deep::log::information(const deep::log::category &cat, const char *message, std::size_t size)
{
    return deep::log::logger(cat, deep::log::level::information, message, size);
}

deep::log::logger deep::log::debug(const deep::log::category &cat, const std::string &message)
{
    return deep::log::debug(cat, message.data(), message.size());
}

deep::log::logger deep::log::debug(const deep::log::category &cat, const char *message)
{
    return deep::log::debug(cat, message, strlen(message));
}

deep::log::logger deep::log::debug(const deep::log::category &cat, const char *message, std::size_t size)
{
    return deep::log::logger(cat, deep::log::level::debug, message, size);
}
