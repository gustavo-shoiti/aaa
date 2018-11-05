#include "deep/core/result_status.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <iostream>

namespace {

class generic_result_category_impl final : public deep::core::result_category
{
public:
    const char *get_name() const noexcept override {
        return "generic";
    }

    std::string get_message(deep::core::result_severity severity, int) const override {
        switch(severity) {
        case deep::core::result_severity::success:
            return "Success";

        case deep::core::result_severity::warning:
            return "Warning";

        case deep::core::result_severity::error:
            return "Error";
        }

        deep::core::show_message_and_exit("Severity não identificado para result_status genérico", 1);
    }
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN result_status_impl
{
    int value_;
    deep::core::result_severity severity_;
    const deep::core::result_category *category_;
    std::unordered_map<std::string, std::string> arguments_;
};

static generic_result_category_impl s_generic_category;
static result_status_impl result_status_null{0, deep::core::result_severity::success, &s_generic_category,
    {
        {"description", "generic error"}
    }};

}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::result_status::data
{
    data() noexcept : ptr_(&result_status_null)
    {
    }

    data(const data &other) : ptr_(&result_status_null) {
        if(other.ptr_ == &result_status_null)
            return;

        this->allocate();

        this->ptr_->value_ = other.ptr_->value_;
        this->ptr_->severity_ = other.ptr_->severity_;
        this->ptr_->category_ = other.ptr_->category_;

        try {
            this->ptr_->arguments_ = other.ptr_->arguments_;
        } catch(std::bad_alloc &) {
            deep::core::show_message_and_exit("Erro ao copiar os arguments de um result_status para outro (std::bad_alloc)", 1);
        } catch(...) {
            throw;
        }
    }

    data(data &&other) noexcept {
        this->ptr_ = other.ptr_;
        other.ptr_ = &result_status_null;
    }

    ~data() {
        if(this->ptr_ != &result_status_null)
            delete this->ptr_;
    }

    void allocate() {
        if(this->ptr_ == &result_status_null) {
            this->ptr_ = new( std::nothrow ) result_status_impl;
            if(this->ptr_ == nullptr) {
                deep::core::show_message_and_exit("Erro ao alocar memoria para o result_status", 1);
            }

            *this->ptr_ = result_status_null;
        }
    }

    void swap(data &other) noexcept {
        this->allocate();

        if(this->ptr_ != &result_status_null && other.ptr_ == &result_status_null)
            other.allocate();

        using std::swap;
        swap(this->ptr_->value_, other.ptr_->value_);
        swap(this->ptr_->severity_, other.ptr_->severity_);
        swap(this->ptr_->category_, other.ptr_->category_);
        swap(this->ptr_->arguments_, other.ptr_->arguments_);
    }

    bool has_failed() const noexcept {
        return this->ptr_->severity_ == deep::core::result_severity::error;
    }

    bool has_seccedded() const noexcept {
        return !this->has_failed();
    }

    int get_value() const noexcept {
        return this->ptr_->value_;
    }

    const deep::core::result_category &get_category() const noexcept {
        return *this->ptr_->category_;
    }

    std::string get_message() const {
        return this->ptr_->category_->get_message(this->ptr_->severity_, this->ptr_->value_);
    }

    void set_severity(deep::core::result_severity s) noexcept {
        this->allocate();
        this->ptr_->severity_ = s;
    }

    deep::core::result_severity get_severity() const noexcept {
        return this->ptr_->severity_;
    }

    void set_argument(const std::string &name, const std::string &value) {
        this->allocate();
        this->ptr_->arguments_[name] = value;
    }

    void set_arguments(const std::unordered_map<std::string, std::string> &args) {
        this->allocate();
        this->ptr_->arguments_ = args;
    }

    std::unordered_map<std::string, std::string> get_arguments() const {
        return this->ptr_->arguments_;
    }

    std::string get_argument_value(const std::string &name) const
    {
        auto it = this->ptr_->arguments_.find(name);

        if(it == this->ptr_->arguments_.end())
            return {};

        return it->second;
    }

    void set_data(const deep::core::result_category &category, deep::core::result_severity severity, int value) noexcept
    {
        this->allocate();
        this->ptr_->arguments_.clear();

        this->ptr_->value_ = value;
        this->ptr_->severity_ = severity;
        this->ptr_->category_ = &category;
    }

    result_status_impl * ptr_ = nullptr;
};

deep::core::result_status::result_status() noexcept = default;
deep::core::result_status::result_status(deep::core::result_status &&) noexcept = default;
deep::core::result_status::result_status(const deep::core::result_status &) = default;
deep::core::result_status::~result_status() = default;

void deep::core::result_status::reset() noexcept
{
    *this = deep::core::result_status{};
}

void deep::core::result_status::swap(deep::core::result_status &other) noexcept
{
    this->impl_->swap(*other.impl_);
}

bool deep::core::result_status::has_failed() const noexcept
{
    return this->impl_->has_failed();
}

bool deep::core::result_status::has_succedded() const noexcept
{
    return this->impl_->has_seccedded();
}

int deep::core::result_status::get_value() const noexcept
{
    return this->impl_->get_value();
}

const deep::core::result_category &deep::core::result_status::get_category() const noexcept
{
    return this->impl_->get_category();
}

std::string deep::core::result_status::get_message() const
{
    return this->impl_->get_message();
}

void deep::core::result_status::set_severity(deep::core::result_severity s) noexcept
{
    this->impl_->set_severity(s);
}

deep::core::result_severity deep::core::result_status::get_severity() const noexcept
{
    return this->impl_->get_severity();
}

void deep::core::result_status::set_argument(const std::string &name, const std::string &value)
{
    this->impl_->set_argument(name, value);
}

void deep::core::result_status::set_arguments(const std::unordered_map<std::string, std::string> &args)
{
    this->impl_->set_arguments(args);
}

std::unordered_map<std::string, std::string> deep::core::result_status::get_arguments() const
{
    return this->impl_->get_arguments();
}

std::string deep::core::result_status::get_argument_value(const std::string &name) const
{
    return this->impl_->get_argument_value(name);
}

deep::core::result_status &deep::core::result_status::operator=(deep::core::result_status &&other) noexcept //= default;
{
    deep::core::result_status tmp{std::move(other)};
    this->swap(tmp);
    return *this;
}

deep::core::result_status& deep::core::result_status::operator=(const deep::core::result_status &other) //= default;
{
    deep::core::result_status tmp{other};
    this->swap(tmp);
    return *this;
}

void deep::core::result_status::set_data(const deep::core::result_category &category, deep::core::result_severity severity, int value) noexcept
{
    this->impl_->set_data(category, severity, value);
}

bool deep::core::result_status::operator==(const deep::core::result_status &b) const noexcept
{
    return this->get_category() == b.get_category() && this->get_value() == b.get_value();
}

bool deep::core::result_status::operator!=(const deep::core::result_status &b) const noexcept
{
    return !(*this == b);
}
