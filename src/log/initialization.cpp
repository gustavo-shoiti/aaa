#include "deep/log/initialization.hpp"

#include "deep/log/detail/configuration.hpp"
#include "deep/log/detail/debug.hpp"
#include "deep/log/detail/journal.hpp"
#include "deep/log/detail/syslog.hpp"

namespace {

deep::log::detail::backend available[] = {
    {"journal", deep::log::detail::journal::initialize, deep::log::detail::journal::create_log, deep::log::detail::journal::finalize},
    {"syslog", deep::log::detail::syslog::initialize, deep::log::detail::syslog::create_log, deep::log::detail::syslog::finalize},
    {"debug", deep::log::detail::debug::initialize, deep::log::detail::debug::create_log, deep::log::detail::debug::finalize}
};

std::vector<deep::log::detail::backend *> active_backend;

}

std::vector<deep::log::detail::backend *> &deep::log::detail::get_active_backend()
{
    return active_backend;
}

bool deep::log::is_backend_available(const std::string &name)
{
    for (auto i: available) {
        if (i.name_ == name)
            return true;
    }

    return false;
}

void deep::log::initialize(const std::vector<std::string> &backend_list, deep::core::result::stack &rs)
{
    for (auto &i : available) {
        for (const auto &j : backend_list) {
            if (i.name_ != j)
                continue;

            i.initialize(rs);
            if (rs.has_failed())
                return;

            active_backend.push_back(&i);
        }
    }
}

void deep::log::finalize()
{
    for (auto &i : active_backend)
        i->finalize();
}

void deep::log::set_rules(const std::string &name, const deep::log::rules &r)
{
    deep::log::detail::configuration::get_instance().set(name, r);
}
