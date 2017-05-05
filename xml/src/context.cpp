#include "deepfw/xml/context.hpp"
#include "deepfw/xml/detail/backend/backend_context.hpp"

static deepfw::xml::detail::backend::backend_context *backend_ctx = DEEPFW_NULLPTR; /* [C++11]: não utilizar ponteiro e mover para dentro de deepfw::xml::context::instance() */

bool deepfw::xml::context::initialize()
{
    return static_cast<deepfw::xml::detail::backend::backend_context *>(this)->initialize_backend();
}

void deepfw::xml::context::finalize()
{
    return static_cast<deepfw::xml::detail::backend::backend_context *>(this)->finalize_backend();
}

bool deepfw::xml::context::thread_initialize()
{
    return static_cast<deepfw::xml::detail::backend::backend_context *>(this)->thread_initialize_backend();
}

void deepfw::xml::context::thread_finalize()
{
    return static_cast<deepfw::xml::detail::backend::backend_context *>(this)->thread_finalize_backend();
}

deepfw::xml::context &deepfw::xml::context::instance()
{
    /* FIXME: este código tem que ser thread-safe */
    /* FIXME: memory leak */
    if(backend_ctx == DEEPFW_NULLPTR)
        backend_ctx = new deepfw::xml::detail::backend::backend_context;

    return *backend_ctx;
}

deepfw::xml::context::context()
{
}

deepfw::xml::context::~context()
{
}
