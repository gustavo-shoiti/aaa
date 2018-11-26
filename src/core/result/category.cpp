#include "deep/core/result/category.hpp"
#include "deep/core/show_message_and_exit.hpp"

deep::core::result::category::~category()
{
}

void deep::core::result::category::item_not_found() const noexcept
{
    deep::core::show_message_and_exit(1, "Status item não identificado: %s", this->get_name());
}
