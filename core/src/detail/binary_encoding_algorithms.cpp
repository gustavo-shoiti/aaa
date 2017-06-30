#include "deepfw/core/detail/binary_encoding_algorithms.hpp"
#include "deepfw/core/detail/binary_encoding_algorithms/hex.hpp"
#include "deepfw/core/detail/binary_encoding_algorithms/base64.hpp"

#include <stdexcept>

namespace {

static deepfw::core::detail::binary_encoding_algorithms::hex hex_binary_alg_instance;
static deepfw::core::detail::binary_encoding_algorithms::base64 base64_binary_alg_instance;

}

deepfw::core::detail::binary_encoding_algorithm_base::~binary_encoding_algorithm_base()
{
}

deepfw::core::detail::binary_encoding_algorithm_base &deepfw::core::detail::get_binary_encoding_algorithm(deepfw::core::binary_encoding enc)
{
    switch(DEEPFW_SCOPEDENUM_GET(enc)) {
    case deepfw::core::binary_encoding::hex:
        return hex_binary_alg_instance;

    case deepfw::core::binary_encoding::base64:
        return base64_binary_alg_instance;
    }

    throw std::logic_error("Codificação binária inválida! Não foi possível obter o algoritimo.");
}
