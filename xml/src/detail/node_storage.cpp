#include "deepfw/xml/detail/node_storage.hpp"

#include "deepfw/core/static_assert.hpp"

deepfw::xml::detail::node_storage::node_storage() : ptr_(DEEPFW_NULLPTR)
{
    DEEPFW_STATIC_ASSERT_FUNC((sizeof(deepfw::xml::detail::node_storage::object_type) >=
                              sizeof(deepfw::xml::detail::node_storage::pointer_type)) &&
                              (deepfw::core::alignment_of<deepfw::xml::detail::node_storage::object_type>::value >=
                              deepfw::core::alignment_of<deepfw::xml::detail::node_storage::pointer_type>::value),
                              "O tamanho e alinhamento do objeto do node_storage deve ser igual ou maior ao tamanho e alinhamento de void *");
}

deepfw::xml::detail::node_iterator_storage::node_iterator_storage()
{
    DEEPFW_STATIC_ASSERT_FUNC((sizeof(deepfw::xml::detail::node_iterator_storage::object_type) >=
                              sizeof(deepfw::xml::detail::node_iterator_storage::pointer_type)) ||
                              (deepfw::core::alignment_of<deepfw::xml::detail::node_iterator_storage::object_type>::value >=
                              deepfw::core::alignment_of<deepfw::xml::detail::node_iterator_storage::pointer_type>::value),
                              "O tamanho e alinhamento do objeto do node_iterator_storage deve ser igual ou maior ao tamanho e alinhamento de void *");
}
