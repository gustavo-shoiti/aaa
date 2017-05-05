#include "deepfw/xml/detail/backend/libxml2/shared_data.hpp"

static deepfw::xml::detail::backend::libxml2::shared_data s_adopted;

deepfw::xml::detail::backend::libxml2::shared_data::shared_data() : count_(1)
{
}

void deepfw::xml::detail::backend::libxml2::shared_data::ref()
{
    this->count_++;
}

unsigned int deepfw::xml::detail::backend::libxml2::shared_data::deref()
{
    return --this->count_;
}

bool deepfw::xml::detail::backend::libxml2::shared_data::is_adopted() const
{
    return this == &s_adopted;
}

deepfw::xml::detail::backend::libxml2::shared_data *deepfw::xml::detail::backend::libxml2::shared_data::get_adopted()
{
    return &s_adopted;
}
