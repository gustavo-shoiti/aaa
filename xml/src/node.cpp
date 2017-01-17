#include "deepframework/xml/node.hpp"

deepframework::xml::node::node() : m_node(DEEPFW_NULLPTR)
{
}

deepframework::xml::node::node(const deepframework::xml::node &other)
    : m_node(other.m_node)
{
}

deepframework::xml::node::~node()
{
}

void deepframework::xml::node::swap(deepframework::xml::node &other)
{
    using std::swap;
    swap(m_node, other.m_node);
}

deepframework::xml::node::iterator deepframework::xml::node::begin()
{
    deepframework::xml::node::iterator it;

    it.m_node = deepframework::xml::node(m_node->children);

    return it;
}

deepframework::xml::node::iterator deepframework::xml::node::end()
{
    return deepframework::xml::node::iterator();
}

deepframework::xml::node::reverse_iterator deepframework::xml::node::rbegin()
{
    return deepframework::xml::node::reverse_iterator(end());
}

deepframework::xml::node::reverse_iterator deepframework::xml::node::rend()
{
    return deepframework::xml::node::reverse_iterator(begin());
}

std::string deepframework::xml::node::name() const
{
    return std::string(reinterpret_cast<const char *>(m_node->name));
}

deepframework::xml::node::node(xmlNode *ptr)
    : m_node(ptr)
{
}

#if defined(DEEPFW_CXXFEATURE_RVALUEREF)
deepframework::xml::node::node(deepframework::xml::node &&other)
{
    m_node = other.m_node;
    other.m_node = DEEPFW_NULLPTR;
}

deepframework::xml::node &deepframework::xml::node::operator=(deepframework::xml::node &&other)
{
    m_node = other.m_node;
    other.m_node = DEEPFW_NULLPTR;
    return *this;
}
#endif

deepframework::xml::node::iterator::iterator()
{
}

deepframework::xml::node::iterator::iterator(const deepframework::xml::node::iterator &other)
    : m_node(other.m_node)
{
}

deepframework::xml::node::iterator::~iterator()
{
}

deepframework::xml::node::iterator &deepframework::xml::node::iterator::operator++()
{
    m_node.m_node = m_node.m_node->next;
    return *this;
}

deepframework::xml::node::iterator &deepframework::xml::node::iterator::operator=(const deepframework::xml::node::iterator &other)
{
    m_node.m_node = other.m_node.m_node;
    return *this;
}

deepframework::xml::node::iterator::pointer deepframework::xml::node::iterator::operator->()
{
    return &m_node;
}

bool deepframework::xml::node::iterator::operator==(const deepframework::xml::node::iterator &other) const
{
    return m_node.m_node == other.m_node.m_node;
}

bool deepframework::xml::node::iterator::operator!=(const deepframework::xml::node::iterator &other) const
{
    return !(*this == other);
}
