#include "deepfw/core/result_status.hpp"

namespace {

class generic_result_category_impl final : public deepfw::core::result_category
{
public:
    const char *get_name() const noexcept override {
        return "generic";
    }

    std::string get_message(deepfw::core::result_severity severity, int) const override {
        switch(severity) {
        case deepfw::core::result_severity::success:
            return "Success";

        case deepfw::core::result_severity::warning:
            return "Warning";

        case deepfw::core::result_severity::error:
            return "Error";
        }

        /* FIXME: implementar algo como Q_UNREACHABLE */
        return "";
    }
};

}

static generic_result_category_impl s_generic_category;

deepfw::core::result_status::result_status() noexcept
    : value_{0},
      severity_{deepfw::core::result_severity::success},
      category_{&s_generic_category}
{
}

deepfw::core::result_status::result_status(deepfw::core::result_status &&other) noexcept
    : result_status()
{
    this->swap(other);
}

void deepfw::core::result_status::reset() noexcept
{
    *this = deepfw::core::result_status{};
}

void deepfw::core::result_status::swap(deepfw::core::result_status &other) noexcept
{
    using std::swap;

    swap(this->value_, other.value_);
    swap(this->severity_, other.severity_);
    swap(this->category_, other.category_);
    swap(this->arguments_, other.arguments_);
}

bool deepfw::core::result_status::has_failed() const noexcept
{
    return this->severity_ == deepfw::core::result_severity::error;
}

bool deepfw::core::result_status::has_succedded() const noexcept
{
    return !this->has_failed();
}

int deepfw::core::result_status::get_value() const noexcept
{
    return this->value_;
}

const deepfw::core::result_category &deepfw::core::result_status::get_category() const noexcept
{
    return *this->category_;
}

std::string deepfw::core::result_status::get_message() const
{
    return this->category_->get_message(this->severity_, this->value_);
}

void deepfw::core::result_status::set_severity(deepfw::core::result_severity s) noexcept
{
    this->severity_ = s;
}

deepfw::core::result_severity deepfw::core::result_status::get_severity() const noexcept
{
    return this->severity_;
}

void deepfw::core::result_status::set_argument(const std::string &name, const std::string &value)
{
    this->arguments_[name] = value;
}

void deepfw::core::result_status::set_arguments(const std::unordered_map<std::string, std::string> &args)
{
    this->arguments_ = args;
}

std::unordered_map<std::string, std::string> deepfw::core::result_status::get_arguments() const
{
    return this->arguments_;
}

std::string deepfw::core::result_status::get_argument_value(const std::string &name) const
{
    auto it = this->arguments_.find(name);

    if(it == this->arguments_.end())
        return {};

    return it->second;
}

deepfw::core::result_status &deepfw::core::result_status::operator=(deepfw::core::result_status &&other) noexcept
{
    deepfw::core::result_status tmp{std::move(other)};
    this->swap(tmp);
    return *this;
}

void deepfw::core::result_status::set_data(const deepfw::core::result_category &category, deepfw::core::result_severity severity, int value) noexcept
{
    this->reset();
    this->value_ = value;
    this->severity_ = severity;
    this->category_ = &category;
}

bool deepfw::core::operator==(const deepfw::core::result_status &a, const deepfw::core::result_status &b) noexcept
{
    return a.get_category() == b.get_category() && a.get_value() == b.get_value();
}

bool deepfw::core::operator!=(const deepfw::core::result_status &a, const deepfw::core::result_status &b) noexcept
{
    return !(a == b);
}
