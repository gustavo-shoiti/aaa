#include "deepfw/xml/element.hpp"
#include "deepfw/xml/detail/backend.hpp"
#include "deepfw/xml/text.hpp"

void deepfw::xml::element::init(const std::string &name)
{
    this->get_context().get_element_handler().construct(this->get_storage(), name);
}

deepfw::xml::element::element(const std::string &name) : deepfw::xml::node(deepfw::xml::detail::get_context())
{
    this->init(name);
}

deepfw::xml::element::element(const std::string &name, const std::string &text) : deepfw::xml::node(deepfw::xml::detail::get_context())
{ 
    this->init(name);
    
    deepfw::xml::text content(text);
    this->append_node(content);
}

deepfw::xml::element::element(const deepfw::xml::element &other) : deepfw::xml::node(other.get_context())
{
    this->get_context().get_element_handler().copy_construct(this->get_storage(), other.get_storage());
}

deepfw::xml::element::~element()
{
    this->get_context().get_element_handler().destruct(this->get_storage());
}

void deepfw::xml::element::set_attribute(const deepfw::xml::attribute &attr)
{
    this->get_context().get_element_handler().set_attribute(this->get_storage(), attr.get_name(), attr.get_value());
}

void deepfw::xml::element::unset_attribute(const std::string &name)
{
    this->get_context().get_element_handler().unset_attribute(this->get_storage(), name);
}

bool deepfw::xml::element::has_attribute(const std::string &name) const
{
    return this->get_context().get_element_handler().get_attribute_value(this->get_storage(), name, DEEPFW_NULLPTR);
}

std::vector<deepfw::xml::attribute> deepfw::xml::element::get_attributes() const
{
    std::vector<deepfw::xml::attribute> attrs;
    const std::vector<std::pair<std::string, std::string> > backend_attrs = this->get_context().get_element_handler().get_attributes(this->get_storage());

    for(unsigned n = 0; n < backend_attrs.size(); ++n)
        attrs.push_back(deepfw::xml::attribute(backend_attrs[n].first, backend_attrs[n].second));

    return attrs;
}

deepfw::core::optional<deepfw::xml::attribute> deepfw::xml::element::get_attribute(const std::string &name) const
{
    std::string attr_value;

    if(this->get_context().get_element_handler().get_attribute_value(this->get_storage(), name, &attr_value))
        return deepfw::core::make_optional<deepfw::xml::attribute>(name, attr_value);

    return deepfw::core::nullopt;
}

deepfw::xml::element &deepfw::xml::element::operator=(const deepfw::xml::element &other)
{
    this->get_context().get_element_handler().copy_assign(this->get_storage(), other.get_storage());
    return *this;
}

deepfw::xml::element::element(deepfw::xml::detail::adopt_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s)
    : deepfw::xml::node(c)
{
    this->get_context().get_element_handler().move_construct(this->get_storage(), s);
    this->get_context().get_element_handler().destruct(s);
}

deepfw::xml::element::element(deepfw::xml::detail::share_storage_t, deepfw::xml::detail::backend_context &c, deepfw::xml::detail::backend_storage &s)
    : deepfw::xml::node(c)
{
    this->get_context().get_element_handler().shared_construct(this->get_storage(), s);
}
