#include "deepfw/xml/detail/backend/backend_base.hpp"
#include "deepfw/xml/detail/backend/libxml2/backend_impl.hpp"

static deepfw::xml::detail::backend::libxml2::backend_impl libxml2_backend_instance;

deepfw::xml::detail::backend::backend_base::backend_base()
{
}

deepfw::xml::detail::backend::backend_base::~backend_base()
{
}

deepfw::xml::detail::backend::backend_base *deepfw::xml::detail::backend::get_backend()
{
    return &libxml2_backend_instance;
}
