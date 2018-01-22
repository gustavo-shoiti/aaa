#include "deepfw/xml/context.hpp"
#include "deepfw/xml/detail/backend.hpp"

static deepfw::xml::detail::backend_context *backend_ctx = nullptr; /* [C++11]: não utilizar ponteiro e mover para dentro de deepfw::xml::context::instance() */

deepfw::xml::context &deepfw::xml::context::instance()
{
    /* FIXME: este código tem que ser thread-safe */
    /* FIXME: memory leak */
    if(backend_ctx == nullptr)
        backend_ctx = new deepfw::xml::detail::backend_context;

    return *backend_ctx;
}

deepfw::xml::context::context()
{
}

deepfw::xml::context::~context()
{
}
