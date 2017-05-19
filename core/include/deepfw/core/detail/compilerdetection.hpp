#ifndef __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED
#define __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED

/*
* Neste arquivo deve ficar todo o código de detecção dos compiladores e
* de suas funcionalidades. Abaixo está a lista de macros que podem ser definidas:
*
* + DEEPFW_COMPILER_<comp>: Identifica qual compilador está sendo utilizado.
*                           Valores possíveis para <comp>:
*
*                               GCC - GNU C Compiler
*
* + DEEPFW_<comp>_MAKEVERSION: Constroi um número inteiro que pode ser utilizado na
*                              comparação da versão do compilador.
*
* + DEEPFW_<comp>_VERSION: Número inteiro com a versão atual do compilador
*
* + DEEPFW_COMPIMPL_<feature>: Macro que expande para a implementação de alguma
*                              funcionalidade do compilador. Esta macro não deve expandir
*                              para um padrão da linguagem (como o alignas do C++11, por exemplo)
*                              mas somente para extensões do compilador.
*                              Valores possíveis para <feature>:
*
*                                  EXPORTSYMBOL - Exporta uma função/variável/tipo (usado em DLL/DSO)
*                                  IMPORTSYMBOL - Importa uma função/variável/tipo (usado em DLL/DSO)
*                                  HIDESYMBOL - Marca uma função/variável/tipo como parte da API interna de uma DLL/DSO
*                                  ALIGNAS - Define o alinhamento de uma função/variável/tipo para o valor
*                                            especificado no parâmetro.
*/

#if defined(__GNUC__)
#define DEEPFW_COMPILER_GCC

#define DEEPFW_GCC_MAKEVERSION( _m_Maj, _m_Min, _m_Rel ) ( ( ( _m_Maj ) * 10000 ) + ( ( _m_Min ) * 100 ) + ( _m_Rel ) )
#define DEEPFW_GCC_VERSION DEEPFW_GCC_MAKEVERSION( __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__ )

#define DEEPFW_COMPIMPL_EXPORTSYMBOL __attribute__((visibility("default")))
#define DEEPFW_COMPIMPL_IMPORTSYMBOL __attribute__((visibility("default")))
#define DEEPFW_COMPIMPL_HIDESYMBOL __attribute__((visibility("hidden")))

#define DEEPFW_COMPIMPL_ALIGNAS(_m_Alignment) __attribute__((aligned(_m_Alignment)))
#else
#error Compiler not supported
#endif

#endif /* __DEEPFW_CORE_DETAIL_COMPILERDETECTION_HPP_INCLUDED */
