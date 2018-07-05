#ifndef __DEEP_CRYPTOGRAPHY_REFERENCE_HPP_INCLUDED
#define __DEEP_CRYPTOGRAPHY_REFERENCE_HPP_INCLUDED

#include "deepfw/cryptography-xml/detail/config.hpp"

#include "deepfw/xml/element.hpp"
#include "deepfw/cryptography-xml/method/digest.hpp"
#include "deepfw/cryptography-xml/method/transform.hpp"

namespace deep {
namespace cryptography {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEP_CRYPTOGRAPHY_XMLLIBRARY_PUBLIC reference
{
public:
    reference(const deep::cryptography::xml::method::digest &digest_method);
    reference(const reference &other);
    reference(reference &&other);
    ~reference();

    void set_id(const std::string &id);
    std::string get_id() const;

    void set_uri(const std::string &uri);
    std::string get_uri() const;

    void set_type(const std::string &type);
    std::string get_type() const;

    void add_transform(const deep::cryptography::xml::method::transform &method);
    std::vector<deep::cryptography::xml::method::transform> get_transforms() const;

    void set_digest_method(const deep::cryptography::xml::method::digest &method);
    deep::cryptography::xml::method::digest get_digest_method() const;

    deep::xml::element get_element_template(deepfw::core::result_status &rs) const;

    reference& operator=(const reference &other);
    reference& operator=(reference &&other);

private:
    struct data;
    deepfw::core::pimpl::container<data> impl_;
};

} /* xml */
DEEPFW_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* __DEEP_CRYPTOGRAPHY_REFERENCE_HPP_INCLUDED */
