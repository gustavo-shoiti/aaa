#ifndef __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_SHARED_DATA_HPP_INCLUDED
#define __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_SHARED_DATA_HPP_INCLUDED

#include "deepfw/xml/detail/config.hpp"

namespace deepfw {
namespace xml {
namespace detail {
namespace backend {
namespace libxml2 {

/* FIXME: criar classe equivalente à std::atomic<> e utiliza-la para contar referencias */
class DEEPFW_XMLLIBRARY_PRIVATE shared_data
{
public:
    shared_data(); /* [C++11]: remover este constructor e utilizar 'default member initializer'  */

    void ref(); /* [C++11]: noexcept */
    unsigned int deref(); /* [C++11]: noexcept */

    bool is_adopted() const; /* [C++11]: noexcept */

    static shared_data *get_adopted(); /* [C++11]: noexcept */

private:
    unsigned int count_;
};

} /* libxml2 */
} /* backend */
} /* detail */
} /* xml */
} /* backend */

#endif /* __DEEPFW_XML_DETAIL_BACKEND_LIBXML2_SHARED_DATA_HPP_INCLUDED */
