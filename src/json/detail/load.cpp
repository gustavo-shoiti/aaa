#include "deep/json/detail/load.hpp"
#include "deep/json/value.hpp"
#include "deep/json/array.hpp"
#include "deep/json/boolean.hpp"
#include "deep/json/number.hpp"
#include "deep/json/object.hpp"
#include "deep/json/string.hpp"
#include "deep/json/null.hpp"
#include "deep/json/status_code.hpp"

#include "rapidjson/istreamwrapper.h"
#include "rapidjson/error/en.h"
#include "rapidjson/document.h"

namespace {

template <typename Encoding, typename Allocator>
deep::json::value deepjson_load_value(const std::string &path, const rapidjson::GenericValue<Encoding, Allocator> &value, deep::core::result::stack &rs);

template <bool Const, typename Value>
deep::json::array deepjson_load_array(const std::string &path, const rapidjson::GenericArray<Const, Value> &array, deep::core::result::stack &rs)
{
    deep::json::array a_rei;

    for(rapidjson::SizeType n = 0; n < array.Size(); n++) {
        deep::json::value valor = deepjson_load_value(path + ".[" + std::to_string(n) + "]", array[n], rs);

        if(rs.has_failed())
            return {};

        a_rei.push_back(valor);
    }

    return a_rei;
}

template <bool Const, typename Value>
deep::json::object deepjson_load_object(const std::string &path, const rapidjson::GenericObject<Const, Value> &object, deep::core::result::stack &rs)
{
    deep::json::object obj;

    for(auto &member : object) {
        deep::json::value valor = deepjson_load_value(path + "." + member.name.GetString(), member.value, rs);

        if(rs.has_failed())
            return {};

        obj.append(deep::core::string_view(member.name.GetString(), member.name.GetStringLength()), valor);
    }

    return obj;
}

template <typename Encoding, typename Allocator>
deep::json::number deepjson_load_number(const std::string &path, const rapidjson::GenericValue<Encoding, Allocator> &value, deep::core::result::stack &rs)
{
    if(value.IsInt())
        return value.GetInt();

    if(value.IsInt64())
        return value.GetInt64();

    if(value.IsUint())
        return value.GetUint();

    if(value.IsUint64())
        return value.GetUint64();

    rs.assign(deep::json::result_code::unsupported_number_value_t(), path);
    return {};
}

template <typename Encoding, typename Allocator>
deep::json::value deepjson_load_value(const std::string &path, const rapidjson::GenericValue<Encoding, Allocator> &value, deep::core::result::stack &rs)
{
    switch (value.GetType()) {
    case rapidjson::Type::kArrayType:
        return deepjson_load_array(path, value.GetArray(), rs);

    case rapidjson::Type::kFalseType:
    case rapidjson::Type::kTrueType:
        return deep::json::boolean(value.GetBool());

    case rapidjson::Type::kNullType:
        return deep::json::null();

    case rapidjson::Type::kNumberType:
        return deepjson_load_number(path, value, rs);

    case rapidjson::Type::kObjectType:
        return deepjson_load_object(path, value.GetObject(), rs);

    case rapidjson::Type::kStringType:
        return deep::json::string(value.GetString(), value.GetStringLength());
    }

    rs.assign(deep::json::result_code::erro_interno_t(), path);
    return {};
}

}

deep::json::document deep::json::detail::load_document(const deep::core::byte_array &data, core::result::stack &rs)
{
    rapidjson::Document document;
    rapidjson::MemoryStream mem_stream(reinterpret_cast<const char*>(data.data()), data.size());
    rapidjson::AutoUTFInputStream<unsigned, rapidjson::MemoryStream> utf_stream(mem_stream);

    document.ParseStream<0, rapidjson::AutoUTF<unsigned>>(utf_stream);

    if(document.HasParseError()) {
        rs.assign(deep::json::result_code::parser_error_t(), rapidjson::GetParseError_En(document.GetParseError()), std::to_string(document.GetErrorOffset()));
        return {};
    }

    deep::json::document doc(deepjson_load_value("doc", document, rs));

    if(rs.has_failed())
        return {};

    return doc;
}
