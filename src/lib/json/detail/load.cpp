#include "deep/json/detail/load.hpp"
#include "deep/json/value.hpp"
#include "deep/json/null.hpp"
#include "deep/json/number.hpp"
#include "deep/json/string.hpp"
#include "deep/json/boolean.hpp"
#include "deep/json/array.hpp"
#include "deep/json/object.hpp"
#include "deep/json/status_code.hpp"

#include "rapidjson/istreamwrapper.h"
#include "rapidjson/error/en.h"
#include "rapidjson/document.h"

namespace {

template <typename Encoding, typename Allocator>
deep::json::value converter_value(const std::string &path, const rapidjson::GenericValue<Encoding, Allocator> &value, deep::core::result::stack &rs);

template <bool Const, typename Value>
deep::json::array converter_array(const std::string &path, const rapidjson::GenericArray<Const, Value> &array, deep::core::result::stack &rs)
{
    deep::json::array a_rei;

    for (rapidjson::SizeType it = 0; it < array.Size(); it++) {
        deep::json::value valor = converter_value((path + ".[" + std::to_string(it) + "]"), array[it], rs);
        if (rs.has_failed()) {
            return {};
        }

        a_rei.append(valor);
    }

    return a_rei;
}

template <bool Const, typename Value>
deep::json::object converter_object(const std::string &path, const rapidjson::GenericObject<Const, Value> &object, deep::core::result::stack &rs)
{
    deep::json::object obj;

    for (auto& it : object) {
        deep::json::value valor(converter_value((path + "." + it.name.GetString()), it.value, rs));
        if (rs.has_failed()) {
            return {};
        }

        obj.set_value(it.name.GetString(), valor);
    }

    return obj;
}

template <typename Encoding, typename Allocator>
deep::json::number converter_number(const std::string &path, const rapidjson::GenericValue<Encoding, Allocator> &value, deep::core::result::stack &rs)
{
    if (value.IsInt())
        return deep::json::number(value.GetInt());

    if (value.IsInt64())
        return deep::json::number(value.GetInt64());

    if (value.IsUint())
        return deep::json::number(value.GetUint());

    if (value.IsUint64())
        return deep::json::number(value.GetUint64());

    rs.assign(deep::json::result_code::unsupported_number_value_t(), path);
    return {};
}

template <typename Encoding, typename Allocator>
deep::json::value converter_value(const std::string &path, const rapidjson::GenericValue<Encoding, Allocator> &value, deep::core::result::stack &rs)
{
    switch (value.GetType()) {
    case rapidjson::Type::kArrayType:
        return converter_array(path, value.GetArray(), rs);

    case rapidjson::Type::kFalseType:
    case rapidjson::Type::kTrueType:
        return deep::json::boolean(value.GetBool());

    case rapidjson::Type::kNullType:
        return deep::json::null();

    case rapidjson::Type::kNumberType:
        return converter_number(path, value, rs);

    case rapidjson::Type::kObjectType:
        return converter_object(path, value.GetObject(), rs);

    case rapidjson::Type::kStringType:
        return deep::json::string(value.GetString());
    }

    rs.assign(deep::json::result_code::unsupported_value_type_t(), path);
    return {};
}

}

deep::json::document deep::json::detail::load_document(const deep::core::byte_array &data, core::result::stack &rs)
{
    rapidjson::Document document;
    rapidjson::MemoryStream mem_stream(reinterpret_cast<const char*>(data.data()), data.size());
    rapidjson::AutoUTFInputStream<unsigned, rapidjson::MemoryStream> utf_stream(mem_stream);
    document.ParseStream<0, rapidjson::AutoUTF<unsigned>>(utf_stream);

    if (document.HasParseError()) {
        rs.assign(deep::json::result_code::parser_error_t(), rapidjson::GetParseError_En(document.GetParseError()), std::to_string(document.GetErrorOffset()));
        return {};
    }

    deep::json::document doc(converter_value("doc", document, rs));
    if (rs.has_failed()) {
        return {};
    }

    return doc;
}
