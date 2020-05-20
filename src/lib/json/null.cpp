#include "deep/json/null.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::null::data
{
};

deep::json::null::null() noexcept = default;
deep::json::null::null(deep::json::null &&) noexcept = default;
deep::json::null::null(const deep::json::null &) noexcept = default;
deep::json::null::~null() noexcept = default;

deep::json::null& deep::json::null::operator=(const deep::json::null &other) noexcept = default;
deep::json::null& deep::json::null::operator=(deep::json::null &&other) noexcept = default;
