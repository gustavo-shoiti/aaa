#include "deepfw/cryptography-xml/key_info.hpp"

DEEPFW_DEFINE_PIMPL(deep::cryptography::xml::key_info, std::vector<deep::xml::element>)

deep::cryptography::xml::key_info::key_info()
{
    deepfw::core::pimpl::construct_data(this);
}

deep::cryptography::xml::key_info::key_info(const key_info &other)
{
    deepfw::core::pimpl::copy_construct_data(this, &other);
}

deep::cryptography::xml::key_info::key_info(key_info &&other) noexcept
{
    deepfw::core::pimpl::move_construct_data(this, &other);
}

deep::cryptography::xml::key_info::~key_info()
{
    deepfw::core::pimpl::destruct_data(this);
}

void deep::cryptography::xml::key_info::add_X509()
{
    /* TODO */
    DEEPFW_D(this);

    deep::xml::element x509_data{"X509Data"};
    x509_data.append_node(deep::xml::element{"X509Certificate"});

    d.insert(d.end(), x509_data);
}

deep::xml::element deep::cryptography::xml::key_info::get_element_template() const
{
    DEEPFW_D(this);

    deep::xml::element key_info{"KeyInfo"};
    for(const auto &e : d)
        key_info.append_node(e);

    return key_info;
}

deep::cryptography::xml::key_info& deep::cryptography::xml::key_info::operator=(const deep::cryptography::xml::key_info &other)
{
    deepfw::core::pimpl::copy_assign_data(this, &other);
    return * this;
}

deep::cryptography::xml::key_info& deep::cryptography::xml::key_info::operator=(deep::cryptography::xml::key_info &&other) noexcept
{
    deepfw::core::pimpl::move_assign_data(this, &other);
    return * this;
}
