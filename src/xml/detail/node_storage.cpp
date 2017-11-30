#include "deepfw/xml/detail/node_storage.hpp"

deepfw::xml::detail::node_storage::node_storage() : ptr_(nullptr)
{
    static_assert((sizeof(deepfw::xml::detail::node_storage::object_type) >= sizeof(deepfw::xml::detail::node_storage::pointer_type)) &&
                  (alignof(deepfw::xml::detail::node_storage::object_type) >= alignof(deepfw::xml::detail::node_storage::pointer_type)),
                  "O tamanho e alinhamento do objeto do node_storage deve ser igual ou maior ao tamanho e alinhamento de void *");
}

deepfw::xml::detail::node_iterator_storage::node_iterator_storage()
{
    static_assert((sizeof(deepfw::xml::detail::node_iterator_storage::object_type) >= sizeof(deepfw::xml::detail::node_iterator_storage::pointer_type)) ||
                  (alignof(deepfw::xml::detail::node_iterator_storage::object_type) >= alignof(deepfw::xml::detail::node_iterator_storage::pointer_type)),
                  "O tamanho e alinhamento do objeto do node_iterator_storage deve ser igual ou maior ao tamanho e alinhamento de void *");
}
