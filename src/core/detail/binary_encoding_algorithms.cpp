#include "deep/core/detail/binary_encoding_algorithms.hpp"
#include "deep/core/detail/binary_encoding_algorithms/hex.hpp"
#include "deep/core/detail/binary_encoding_algorithms/base64.hpp"

#include <stdexcept>

namespace {

//static deep::core::detail::binary_encoding_algorithms::hex hex_binary_alg_instance;
//static deep::core::detail::binary_encoding_algorithms::base64 base64_binary_alg_instance;

}

deep::core::detail::binary_encoding_algorithm_base::~binary_encoding_algorithm_base()
{
}

deep::core::detail::binary_encoding_algorithm_base &deep::core::detail::get_binary_encoding_algorithm(deep::core::binary_encoding enc)
{
    switch(enc) {
//    case deep::core::binary_encoding::hex:
//        return hex_binary_alg_instance;

    default:
        break;
//    case deep::core::binary_encoding::base64:
//        return base64_binary_alg_instance;
    }

    throw std::logic_error("Codificação binária inválida! Não foi possível obter o algoritimo.");
}
