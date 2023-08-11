#include "deep/core/text_formatter.hpp"
#include "deep/core/string_converter.hpp"
#include "deep/core/propagate_const.hpp"

#include <string>
#include <regex>
#include <unordered_map>

namespace {

struct DEEPBASE_CORE_VISIBILITY_HIDDEN argument_data
{
    argument_data() = default;
    argument_data(const argument_data &) = default;
    ~argument_data() = default;
    
    std::string arg_name_;
    std::string arg_params_;
    std::string full_arg_;
    std::size_t begin_;
    std::size_t end_;
};

}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::argument::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<argument_data *>;

    static auto &get_storage(deep::core::argument *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::core::argument *i) noexcept {
        return i->impl_;
    }
};

deep::core::argument::argument()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::core::argument::argument(const deep::core::argument &other)
    : argument()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new argument_data(*p_other.get());
    }
}

deep::core::argument::~argument()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::core::argument::set_name(const std::string &value)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new argument_data;

    p->arg_name_ = value;
}

std::string deep::core::argument::get_name() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->arg_name_;
}

void deep::core::argument::set_begin(const std::size_t &index)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new argument_data;

    p->begin_ = index;
}

std::size_t deep::core::argument::get_begin() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->begin_;
}

void deep::core::argument::set_end(const std::size_t &index)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new argument_data;

    p->end_ = index;
}

std::size_t deep::core::argument::get_end() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->end_;
}

void deep::core::argument::set_params(const std::string &params)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new argument_data;

    p->arg_params_ = params;
}

std::string deep::core::argument::get_params() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->arg_params_;
}

void deep::core::argument::set_full_arg(const std::string &arg)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new argument_data;

    p->full_arg_ = arg;
}

std::string deep::core::argument::get_full_arg() const
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->full_arg_;
}

deep::core::argument &deep::core::argument::operator=(const deep::core::argument &other)
{
    deep::core::argument(other).swap(*this);
    return *this;
}

void deep::core::argument::swap(deep::core::argument &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

/*text_formatter*/

namespace {

struct DEEPBASE_CORE_VISIBILITY_HIDDEN text_formatter_data
{
    text_formatter_data() = default;
    ~text_formatter_data() = default;
    text_formatter_data(const text_formatter_data &) = default;
    text_formatter_data (text_formatter_data &&) noexcept = default;
    
    std::string str_;
    std::vector<deep::core::argument> arguments_;
    std::unordered_map<std::string, std::string> escape_args_;
};

}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::text_formatter::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<text_formatter_data *>;

    static auto &get_storage(deep::core::text_formatter *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::core::text_formatter *i) noexcept {
        return i->impl_;
    }
};

deep::core::text_formatter::text_formatter()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::core::text_formatter::text_formatter(const deep::core::text_formatter &other)
    : text_formatter()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new text_formatter_data(*p_other.get());
    }
}

deep::core::text_formatter::text_formatter(deep::core::text_formatter &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::core::text_formatter::~text_formatter()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

/* static */ deep::core::text_formatter deep::core::text_formatter::parser(deep::core::string_view str)
{
    deep::core::text_formatter formatter;
    auto &p = deep::core::pimpl::get(&formatter);
    if (p == nullptr)
        p = new text_formatter_data;

    p->str_ = std::string(str.data(), str.size());

    std::regex rx{"\\{([0-9]+)(?:\\: ([^{]*))?\\}"};

    for(auto it = std::cregex_iterator(str.begin(), str.end(), rx); it != std::cregex_iterator(); ++it) {
        deep::core::argument arg;
        arg.set_name(it->str(1));
        arg.set_full_arg(it->str());
        arg.set_begin(it->position());
        arg.set_end(it->position() + it->length());

        if (it->size() > 1) {
            arg.set_params(it->str(2));
        }

        p->arguments_.push_back(arg);
    }

    return formatter;
}

bool deep::core::text_formatter::has_arg_escape(std::size_t arg_index)
{
    char index[4]{};
    std::size_t size = sizeof (index) / sizeof (*index);

    if (deep::core::to_chars(index, size, arg_index) != deep::core::converter_status::success)
        return false;

    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new text_formatter_data;

    for (auto arg : p->arguments_) {
        if (arg.get_name() == index)
            return true;
    }

    return false;
}

bool deep::core::text_formatter::has_arg_args(std::size_t arg_index)
{
    char index[4]{};
    std::size_t size = sizeof (index) / sizeof (*index);

    if (deep::core::to_chars(index, size, arg_index) != deep::core::converter_status::success)
        return false;

    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new text_formatter_data;

    for (auto arg : p->arguments_) {
        if (arg.get_name() == index)
            return !arg.get_params().empty();
    }

    return false;
}

std::vector<deep::core::argument> deep::core::text_formatter::get_arguments()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->arguments_;
}

deep::core::text_formatter &deep::core::text_formatter::replace_arg_escape_impl(const std::string &arg, const std::string &value)
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new text_formatter_data;

    p->escape_args_[arg] = value;
    return *this;
}

std::string deep::core::text_formatter::make_string()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    std::string str = p->str_;
    for (std::vector<deep::core::argument>::reverse_iterator it = p->arguments_.rbegin(); it != p->arguments_.rend(); ++it) {
        str.replace(it->get_begin(), (it->get_end() - it->get_begin()), p->escape_args_[it->get_full_arg()]);
    }

    return str;
}

deep::core::text_formatter &deep::core::text_formatter::operator=(const deep::core::text_formatter &other)
{
    deep::core::text_formatter(other).swap(*this);
    return *this;
}

deep::core::text_formatter &deep::core::text_formatter::operator=(deep::core::text_formatter &&other) noexcept
{
    deep::core::text_formatter(std::move(other)).swap(*this);
    return *this;
}

void deep::core::text_formatter::swap(deep::core::text_formatter &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
