#include "deep/core/expected.hpp"
#include "deep/core/show_message_and_exit.hpp"

void *deep::core::detail::expected_dummy_value_handler(deep::core::detail::expected_data_handler_action, const void *, void *, void *)
{
    deep::core::show_message_and_exit(1, "A função %s foi chamada", __func__);
    return nullptr;
}
