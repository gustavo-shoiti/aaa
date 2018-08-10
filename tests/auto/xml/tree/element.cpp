#include "deepfw/xml/element.hpp"
#include "deepfw/xml/status_code.hpp"

#include "gtest/gtest.h"

TEST(XmlElementTest, NamespaceDeclarationWorks) {
    deep::xml::element e("test01");
    deepfw::core::result_status rs;

    ASSERT_EQ(0, e.get_namespace_range().size());

    deep::xml::namespace_id *new_ns = e.append_namespace(deep::xml::namespace_id("n", "http://example.com"), rs);

    ASSERT_TRUE(rs.has_succedded());
    EXPECT_EQ("n", new_ns->get_prefix());
    EXPECT_EQ("http://example.com", new_ns->get_uri());
    EXPECT_EQ(&e, new_ns->get_parent_element());
    EXPECT_EQ(1, e.get_namespace_range().size());
}

TEST(XmlElementTest, DontAllowDuplicatedNamespaceDeclaration) {
    deep::xml::element e("test01");
    deep::xml::namespace_id ns01("a", "http://example.com/schemas/v1");
    deep::xml::namespace_id ns02("a", "http://example.com/schemas/v1");
    deep::xml::namespace_id ns03("a", "http://example.com/schemas/v2");
    deepfw::core::result_status rs;

    ASSERT_EQ(0, e.get_namespace_range().size());

    e.append_namespace(ns01, rs);

    ASSERT_TRUE(rs.has_succedded());
    EXPECT_EQ(1, e.get_namespace_range().size());

    rs.reset();
    e.append_namespace(ns02, rs);

    ASSERT_TRUE(rs.has_failed());
    EXPECT_EQ(deep::xml::status_code::namespace_already_exists, rs);
    EXPECT_EQ(1, e.get_namespace_range().size());

    rs.reset();
    e.append_namespace(ns03, rs);

    ASSERT_TRUE(rs.has_failed());
    EXPECT_EQ(deep::xml::status_code::namespace_mismatch, rs);
    EXPECT_EQ(1, e.get_namespace_range().size());
}

TEST(XmlElementTest, AttributeDeclarationWorks) {
    deep::xml::element e("el");
    deepfw::core::result_status rs;

    ASSERT_EQ(0, e.get_attribute_range().size());

    deep::xml::attribute *new_attr = e.append_attribute(deep::xml::attribute("attr01", "attr_value"), rs);

    ASSERT_TRUE(rs.has_succedded());
    EXPECT_EQ("attr01", new_attr->get_name());
    EXPECT_EQ("attr_value", new_attr->get_value());
    EXPECT_EQ(&e, new_attr->get_parent_element());
    EXPECT_EQ(1, e.get_attribute_range().size());
}

TEST(XmlElementTest, DontAllowDuplicatedAttributeDeclaration) {
    deep::xml::element e("el");
    deep::xml::namespace_id ns01("ns01", "http://example.com");
    deep::xml::attribute attr01("attr01", "attr_value");
    deep::xml::attribute attr01_with_ns("attr01", "attr_value", ns01);
    deepfw::core::result_status rs;

    e.append_namespace(ns01, rs);

    ASSERT_TRUE(rs.has_succedded());
    ASSERT_EQ(0, e.get_attribute_range().size());

    e.append_attribute(attr01, rs);

    ASSERT_TRUE(rs.has_succedded());
    EXPECT_EQ(1, e.get_attribute_range().size());

    e.append_attribute(attr01, rs);

    ASSERT_TRUE(rs.has_failed());
    EXPECT_EQ(deep::xml::status_code::attribute_already_exists, rs);
    EXPECT_EQ(1, e.get_attribute_range().size());

    rs.reset();
    e.append_attribute(attr01_with_ns, rs);

    ASSERT_TRUE(rs.has_succedded());
    EXPECT_EQ(2, e.get_attribute_range().size());

    e.append_attribute(attr01_with_ns, rs);

    ASSERT_TRUE(rs.has_failed());
    EXPECT_EQ(deep::xml::status_code::attribute_already_exists, rs);
    EXPECT_EQ(2, e.get_attribute_range().size());
}

TEST(XmlElementTest, DeclaringDefaultNamespaceUpdatesAllRequiredReferences) {
    deepfw::core::result_status rs;
    deep::xml::element endereco("endereco");

    deep::xml::namespace_id * const e2_ns = endereco.append_namespace(deep::xml::namespace_id("e2", "http://example.com/schemas/v2/endereco"), rs);

    ASSERT_TRUE(rs.has_succedded());

    endereco.append_node(deep::xml::element("rua"))->append_node(deep::xml::text("Nome Dificil de Escrever"));
    endereco.append_node(deep::xml::element("numero"))->append_node(deep::xml::text("1234"));

    deep::xml::element * const referencia_el = endereco.append_node(deep::xml::element("ponto_referencia"));

    referencia_el->set_associated_namespace("e2", rs);

    ASSERT_TRUE(rs.has_succedded());

    auto node_range = endereco.get_node_range();

    ASSERT_EQ(3, node_range.size());
    ASSERT_EQ(nullptr, endereco.get_associated_namespace());

    auto it = node_range.begin();

    ASSERT_EQ(nullptr, it++->as_element()->get_associated_namespace());
    ASSERT_EQ(nullptr, it++->as_element()->get_associated_namespace());
    ASSERT_EQ(e2_ns, it++->as_element()->get_associated_namespace());

    deep::xml::namespace_id * const default_ns = endereco.append_namespace(deep::xml::namespace_id("", "http://example.com/schemas/v1/endereco"), rs);

    ASSERT_TRUE(rs.has_succedded());

    EXPECT_EQ(default_ns, endereco.get_associated_namespace());

    it = node_range.begin();

    EXPECT_EQ(default_ns, it++->as_element()->get_associated_namespace());
    EXPECT_EQ(default_ns, it++->as_element()->get_associated_namespace());
    EXPECT_EQ(e2_ns, it++->as_element()->get_associated_namespace());
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
