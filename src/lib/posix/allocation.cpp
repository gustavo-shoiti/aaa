#include "deep/posix/allocation.hpp"

deep::core::expected<void *, deep::posix::error_code> deep::posix::malloc(std::size_t size)
{
    void * ptr = ::malloc(size);
    if (ptr == nullptr)
        return deep::core::make_unexpected(deep::posix::get_current_error_code());

    return ptr;
}

deep::core::expected<void, deep::posix::error_code> deep::posix::free(void * ptr)
{
    /*
     * Até o momento (2021-9-21) a função free não retorna nenhum erro,
     * mas foi optado deixar o 'error_code' caso seja necessário no futuro.
    */

    ::free(ptr);
    return {};
}
