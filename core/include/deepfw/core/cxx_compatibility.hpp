#ifndef __DEEPFW_CORE_CXX_COMPATIBILITY_HPP_INCLUDED
#define __DEEPFW_CORE_CXX_COMPATIBILITY_HPP_INCLUDED

#include "deepfw/core/detail/config.hpp"

/*
* ATENÇÃO: Não defina macros que podem influenciar nos simbolos de acordo
*          com a versão do C++, elas devem ser definidas no "deepfw/core/detail/config.hpp"
*          e de uma maneira que não altere o símbolo mesmo que haja mudança em algum
*          parâmetro de compilação.
*/

#if __cplusplus >= 201103L
#define DEEPFW_FINAL final
#define DEEPFW_OVERRIDE override
#else
#define DEEPFW_FINAL
#define DEEPFW_OVERRIDE
#endif

#endif /* __DEEPFW_CORE_CXX_COMPATIBILITY_HPP_INCLUDED */
