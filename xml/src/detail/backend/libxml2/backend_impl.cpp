#include "deepfw/xml/detail/backend/libxml2/backend_impl.hpp"

/* FIXME: Utilizar xmlInitParser() e xmlCleanupParser() para evitar memory leak */

/* TODO: inicializar callbacks para tratamento de erros nessas funções */

bool deepfw::xml::detail::backend::libxml2::backend_impl::on_global_initialize()
{
    return true;
}

void deepfw::xml::detail::backend::libxml2::backend_impl::on_global_finalize()
{
}

bool deepfw::xml::detail::backend::libxml2::backend_impl::on_thread_initialize()
{
    return true;
}

void deepfw::xml::detail::backend::libxml2::backend_impl::on_thread_finalize()
{
}
