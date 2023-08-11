#ifndef DEEP_CRYPTOGRAPHY_REFERENCE_HPP_INCLUDED
#define DEEP_CRYPTOGRAPHY_REFERENCE_HPP_INCLUDED

#include "deep/cryptography/xml/config.h"

#include "deep/xml/element.hpp"
#include "deep/cryptography/xml/method/digest.hpp"
#include "deep/cryptography/xml/method/transform.hpp"

namespace deep {
namespace cryptography {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace xml {

class DEEPBASE_CRYPTOGRAPHYXML_VISIBILITY_CLASS reference
{
public:
    struct pimpl_allocator_type;

    reference(const deep::cryptography::xml::method::digest &digest_method);
    reference(const reference &other);
    reference(reference &&other) noexcept;
    ~reference();
    reference& operator=(const reference &other);
    reference& operator=(reference &&other) noexcept;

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

    deep::xml::element get_element_template(deep::core::result::stack &rs) const;


    void swap(reference &other) noexcept;
    
private:
    deep::core::pimpl::storage<reference> impl_;
};

} /* xml */
DEEPBASE_VERSIONNAMESPACE_END
} /* cryptography */
} /* deep */

#endif /* DEEP_CRYPTOGRAPHY_REFERENCE_HPP_INCLUDED */
