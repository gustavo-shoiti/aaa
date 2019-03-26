#include "deep/core/text_formatter.hpp"
#include "deep/core/string_converter.hpp"

#include <string>
#include <regex>
#include <unordered_map>

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::argument::data
{
    std::string arg_name_;
    std::string arg_params_;
    std::string full_arg_;
    std::size_t begin_;
    std::size_t end_;
};

deep::core::argument::argument() = default;
deep::core::argument::argument(const deep::core::argument &) = default;
deep::core::argument::~argument() = default;

void deep::core::argument::set_name(const std::string &value)
{
    this->impl_->arg_name_ = value;
}

std::string deep::core::argument::get_name() const
{
    return this->impl_->arg_name_;
}

void deep::core::argument::set_begin(const std::size_t &index)
{
    this->impl_->begin_ = index;
}

std::size_t deep::core::argument::get_begin() const
{
    return this->impl_->begin_;
}

void deep::core::argument::set_end(const std::size_t &index)
{
    this->impl_->end_ = index;
}

std::size_t deep::core::argument::get_end() const
{
    return this->impl_->end_;
}

void deep::core::argument::set_params(const std::string &params)
{
    this->impl_->arg_params_ = params;
}

std::string deep::core::argument::get_params() const
{
    return this->impl_->arg_params_;
}

void deep::core::argument::set_full_arg(const std::string &arg)
{
    this->impl_->full_arg_ = arg;
}

std::string deep::core::argument::get_full_arg() const
{
    return this->impl_->full_arg_;
}

deep::core::argument &deep::core::argument::operator=(const deep::core::argument &) = default;

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::text_formatter::data
{
    std::string str_;
    std::vector<deep::core::argument> arguments_;
    std::unordered_map<std::string, std::string> escape_args_;
};

deep::core::text_formatter::text_formatter() = default;
deep::core::text_formatter::text_formatter(const deep::core::text_formatter &) = default;
deep::core::text_formatter::text_formatter(deep::core::text_formatter &&) = default;
deep::core::text_formatter::~text_formatter() = default;

/* static */ deep::core::text_formatter deep::core::text_formatter::parser(deep::core::string_view str)
{
    deep::core::text_formatter formatter;
    formatter.impl_->str_ = std::string(str.data(), str.size());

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

        formatter.impl_->arguments_.push_back(arg);
    }

    return formatter;
}

bool deep::core::text_formatter::has_arg_escape(std::size_t arg_index)
{
    char index[4]{};
    std::size_t size = sizeof (index) / sizeof (*index);

    if (deep::core::to_chars(index, size, arg_index) != deep::core::converter_status::success)
        return false;

    for (auto arg : this->impl_->arguments_) {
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

    for (auto arg : this->impl_->arguments_) {
        if (arg.get_name() == index)
            return !arg.get_params().empty();
    }

    return false;
}

std::vector<deep::core::argument> deep::core::text_formatter::get_arguments()
{
    return this->impl_->arguments_;
}

deep::core::text_formatter &deep::core::text_formatter::replace_arg_escape_impl(const std::string &arg, const std::string &value)
{
    this->impl_->escape_args_[arg] = value;
    return *this;
}

std::string deep::core::text_formatter::make_string()
{
    std::string str = this->impl_->str_;
    for (std::vector<deep::core::argument>::reverse_iterator it = this->impl_->arguments_.rbegin(); it != this->impl_->arguments_.rend(); ++it) {
        str.replace(it->get_begin(), (it->get_end() - it->get_begin()), this->impl_->escape_args_[it->get_full_arg()]);
    }

    return str;
}

deep::core::text_formatter &deep::core::text_formatter::operator=(const deep::core::text_formatter &) = default;
deep::core::text_formatter &deep::core::text_formatter::operator=(deep::core::text_formatter &&) = default;
