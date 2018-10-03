#include "deep/json/value.hpp"
#include "deep/json/status_code.hpp"

#include "deep/core/variant.hpp"

namespace {

struct is_value
{
    std::string operator()(const deep::json::array &) const
    {
        return "array";
    }

    std::string operator()(const deep::json::boolean &) const
    {
        return "bool";
    }

    std::string operator()(const deep::json::null &) const
    {
        return "null";
    }

    std::string operator()(const deep::json::number &) const
    {
        return "number";
    }

    std::string operator()(const deep::json::object &) const
    {
        return "object";
    }

    std::string operator()(const deep::json::string &) const
    {
        return "string";
    }
};

}

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::value::data {
    deep::core::variant<deep::json::null, deep::json::array, deep::json::number, deep::json::string, deep::json::object, deep::json::boolean> tipo_;
};

deep::json::value::value() = default;
deep::json::value::value(deep::json::value &&) = default;
deep::json::value::value(const deep::json::value &) = default;
deep::json::value::~value() = default;

deep::json::value::value(const deep::json::null &null)      { this->impl_->tipo_ = null; }
deep::json::value::value(const deep::json::boolean &bool_t) { this->impl_->tipo_ = bool_t; }
deep::json::value::value(const deep::json::string &string)  { this->impl_->tipo_ = string; }
deep::json::value::value(const deep::json::array &array)    { this->impl_->tipo_ = array; }
deep::json::value::value(const deep::json::object &object)  { this->impl_->tipo_ = object; }
deep::json::value::value(const deep::json::number &number)  { this->impl_->tipo_ = number; }

bool deep::json::value::is_array() const
{
    return deep::core::holds_alternative<deep::json::array>(this->impl_->tipo_);
}

deep::json::array & deep::json::value::as_array() &
{
    return deep::core::get<deep::json::array>(this->impl_->tipo_);
}

const deep::json::array & deep::json::value::as_array() const &
{
    return deep::core::get<deep::json::array>(this->impl_->tipo_);
}

deep::json::array && deep::json::value::as_array() &&
{
    return std::move(deep::core::get<deep::json::array>(this->impl_->tipo_));
}

const deep::json::array && deep::json::value::as_array() const &&
{
    return std::move(deep::core::get<deep::json::array>(this->impl_->tipo_));
}

deep::json::array deep::json::value::get_array(deep::core::result::stack &rs) const
{
    if (this->is_array())
        return deep::core::get<deep::json::array>(this->impl_->tipo_);

    rs.assign(deep::json::result_code::required_value_type_t(), "value_array", deep::core::visit(is_value(), this->impl_->tipo_));
    return {};
}

bool deep::json::value::is_bool() const
{
    return deep::core::holds_alternative<deep::json::boolean>(this->impl_->tipo_);
}

deep::json::boolean & deep::json::value::as_bool() &
{
    return deep::core::get<deep::json::boolean>(this->impl_->tipo_);
}

const deep::json::boolean & deep::json::value::as_bool() const &
{
    return deep::core::get<deep::json::boolean>(this->impl_->tipo_);
}

deep::json::boolean && deep::json::value::as_bool() &&
{
    return std::move(deep::core::get<deep::json::boolean>(this->impl_->tipo_));
}

const deep::json::boolean && deep::json::value::as_bool() const &&
{
    return std::move(deep::core::get<deep::json::boolean>(this->impl_->tipo_));
}

deep::json::boolean deep::json::value::get_bool(deep::core::result::stack &rs) const
{
    if (this->is_bool())
        return deep::core::get<deep::json::boolean>(this->impl_->tipo_);

    rs.assign(deep::json::result_code::required_value_type_t(), "value_bool", deep::core::visit(is_value(), this->impl_->tipo_));
    return {};
}

bool deep::json::value::is_null() const
{
    return deep::core::holds_alternative<deep::json::null>(this->impl_->tipo_);
}

deep::json::null & deep::json::value::as_null() &
{
    return deep::core::get<deep::json::null>(this->impl_->tipo_);
}

const deep::json::null & deep::json::value::as_null() const &
{
    return deep::core::get<deep::json::null>(this->impl_->tipo_);
}

deep::json::null && deep::json::value::as_null() &&
{
    return std::move(deep::core::get<deep::json::null>(this->impl_->tipo_));
}

const deep::json::null && deep::json::value::as_null() const &&
{
    return std::move(deep::core::get<deep::json::null>(this->impl_->tipo_));
}

deep::json::null deep::json::value::get_null(deep::core::result::stack &rs) const
{
    if (this->is_null())
        return deep::core::get<deep::json::null>(this->impl_->tipo_);

    rs.assign(deep::json::result_code::required_value_type_t(), "value_null", deep::core::visit(is_value(), this->impl_->tipo_));
    return {};
}

bool deep::json::value::is_number() const
{
    return deep::core::holds_alternative<deep::json::number>(this->impl_->tipo_);
}

deep::json::number & deep::json::value::as_number() &
{
    return deep::core::get<deep::json::number>(this->impl_->tipo_);
}

const deep::json::number & deep::json::value::as_number() const &
{
    return deep::core::get<deep::json::number>(this->impl_->tipo_);
}

deep::json::number && deep::json::value::as_number() &&
{
    return std::move(deep::core::get<deep::json::number>(this->impl_->tipo_));
}

const deep::json::number && deep::json::value::as_number() const &&
{
    return std::move(deep::core::get<deep::json::number>(this->impl_->tipo_));
}

deep::json::number deep::json::value::get_number(deep::core::result::stack &rs) const
{
    if (this->is_number())
        return deep::core::get<deep::json::number>(this->impl_->tipo_);

    rs.assign(deep::json::result_code::required_value_type_t(), "value_number", deep::core::visit(is_value(), this->impl_->tipo_));
    return {};
}


bool deep::json::value::is_object() const
{
    return deep::core::holds_alternative<deep::json::object>(this->impl_->tipo_);
}

deep::json::object & deep::json::value::as_object() &
{
    return deep::core::get<deep::json::object>(this->impl_->tipo_);
}

const deep::json::object & deep::json::value::as_object() const &
{
    return deep::core::get<deep::json::object>(this->impl_->tipo_);
}

deep::json::object && deep::json::value::as_object() &&
{
    return std::move(deep::core::get<deep::json::object>(this->impl_->tipo_));
}

const deep::json::object && deep::json::value::as_object() const &&
{
    return std::move(deep::core::get<deep::json::object>(this->impl_->tipo_));
}

deep::json::object deep::json::value::get_object(deep::core::result::stack &rs) const
{
    if (this->is_object())
        return deep::core::get<deep::json::object>(this->impl_->tipo_);

    rs.assign(deep::json::result_code::required_value_type_t(), "value_object", deep::core::visit(is_value(), this->impl_->tipo_));
    return {};
}

bool deep::json::value::is_string() const
{
    return deep::core::holds_alternative<deep::json::string>(this->impl_->tipo_);
}

deep::json::string & deep::json::value::as_string() &
{
    return deep::core::get<deep::json::string>(this->impl_->tipo_);
}

const deep::json::string & deep::json::value::as_string() const &
{
    return deep::core::get<deep::json::string>(this->impl_->tipo_);
}

deep::json::string && deep::json::value::as_string() &&
{
    return std::move(deep::core::get<deep::json::string>(this->impl_->tipo_));
}

const deep::json::string && deep::json::value::as_string() const &&
{
    return std::move(deep::core::get<deep::json::string>(this->impl_->tipo_));
}

deep::json::string deep::json::value::get_string(deep::core::result::stack &rs) const
{
    if (this->is_string())
        return deep::core::get<deep::json::string>(this->impl_->tipo_);

    rs.assign(deep::json::result_code::required_value_type_t(), "value_string", deep::core::visit(is_value(), this->impl_->tipo_));
    return {};
}

deep::json::value& deep::json::value::operator=(const deep::json::value &other) = default;
deep::json::value& deep::json::value::operator=(deep::json::value &&other) = default;
