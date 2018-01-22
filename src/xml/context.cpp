#include "deepfw/xml/context.hpp"
#include "deepfw/xml/detail/backend.hpp"

deepfw::xml::context &deepfw::xml::context::instance()
{
    static deepfw::xml::detail::backend_context s_ctx;
    return s_ctx;
}

deepfw::xml::context::context()
{
}

deepfw::xml::context::~context()
{
}
