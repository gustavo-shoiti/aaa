#include "deep/xml/document.hpp"
#include "deep/xml/element.hpp"
#include "deep/xml/result_category.hpp"

#include "deep/launcher/initialization.hpp"

#include "gtest/gtest.h"

TEST(XmlElementTest, NamespaceDeclarationWorks) {
    deep::xml::element e("test01");
    deep::core::result::stack rs;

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
    deep::core::result::stack rs;

    ASSERT_EQ(0, e.get_namespace_range().size());

    e.append_namespace(ns01, rs);

    ASSERT_TRUE(rs.has_succedded());
    EXPECT_EQ(1, e.get_namespace_range().size());

    rs.reset();
    e.append_namespace(ns02, rs);

    ASSERT_TRUE(rs.has_failed());
    EXPECT_EQ(deep::xml::tree_result_code::namespace_already_exists_t(), rs);
    EXPECT_EQ(1, e.get_namespace_range().size());

    rs.reset();
    e.append_namespace(ns03, rs);

    ASSERT_TRUE(rs.has_failed());
    EXPECT_EQ(deep::xml::tree_result_code::namespace_mismatch_t(), rs);
    EXPECT_EQ(1, e.get_namespace_range().size());
}

TEST(XmlElementTest, AttributeDeclarationWorks) {
    deep::xml::element e("el");
    deep::core::result::stack rs;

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
    deep::core::result::stack rs;

    e.append_namespace(ns01, rs);

    ASSERT_TRUE(rs.has_succedded());
    ASSERT_EQ(0, e.get_attribute_range().size());

    e.append_attribute(attr01, rs);

    ASSERT_TRUE(rs.has_succedded());
    EXPECT_EQ(1, e.get_attribute_range().size());

    e.append_attribute(attr01, rs);

    ASSERT_TRUE(rs.has_failed());
    EXPECT_EQ(deep::xml::tree_result_code::attribute_already_exists_t(), rs);
    EXPECT_EQ(1, e.get_attribute_range().size());

    rs.reset();
    e.append_attribute(attr01_with_ns, rs);

    ASSERT_TRUE(rs.has_succedded());
    EXPECT_EQ(2, e.get_attribute_range().size());

    e.append_attribute(attr01_with_ns, rs);

    ASSERT_TRUE(rs.has_failed());
    EXPECT_EQ(deep::xml::tree_result_code::attribute_already_exists_t(), rs);
    EXPECT_EQ(2, e.get_attribute_range().size());
}

TEST(XmlElementTest, DeclaringDefaultNamespaceUpdatesAllRequiredReferences) {
    deep::core::result::stack rs;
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

TEST(XmlElementTest, DocumentAssign) {
    deep::core::result::stack rs;

    deep::launcher::global_initialize(rs);
    ASSERT_TRUE(rs.has_succedded());

    deep::core::byte_array bytes1 = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><retEnviNFe xmlns=\"http://www.portalfiscal.inf.br/nf\" versao=\"4.00\"><tpAmb>2</tpAmb><verAplic>SP_NFE_PL009_V4</verAplic><cStat>103</cStat><xMotivo>Lote recebido com sucesso</xMotivo><cUF>35</cUF><dhRecbto>2018-10-01T10:42:23-03:00</dhRecbto><infRec><nRec>351000123992786</nRec><tMed>1</tMed></infRec></retEnviNFe>";
    deep::core::byte_array bytes2 = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><retConsReciNFe xmlns=\"http://www.portalfiscal.inf.br/nfe\" versao=\"4.00\"><tpAmb>2</tpAmb><verAplic>SP_NFE_PL009_V4</verAplic><nRec>351000123991382</nRec><cStat>104</cStat><xMotivo>Lote processado</xMotivo><cUF>35</cUF><dhRecbto>2018-10-01T10:08:09-03:00</dhRecbto><protNFe versao=\"4.00\"><infProt><tpAmb>2</tpAmb><verAplic>SP_NFE_PL_008i2</verAplic><chNFe>35180897531835000100550360256860071082655982</chNFe><dhRecbto>2018-10-01T10:08:08-03:00</dhRecbto><cStat>502</cStat><xMotivo>Rejeição: Erro na Chave de Acesso - Campo Id não corresponde à concatenação dos campos correspondentes</xMotivo></infProt></protNFe></retConsReciNFe>";

    deep::xml::document doc1 = deep::xml::document::load(bytes1, rs);
    ASSERT_TRUE(rs.has_succedded());

    deep::xml::document doc2 = deep::xml::document::load(bytes2, rs);
    ASSERT_TRUE(rs.has_succedded());

    doc1 = doc2;

    deep::core::byte_array doc1_saved = deep::xml::document::save(doc1, rs);
    ASSERT_TRUE(rs.has_succedded());

    deep::core::byte_array doc2_saved = deep::xml::document::save(doc2, rs);
    ASSERT_TRUE(rs.has_succedded());

    std::string str_1(doc1_saved.data(), doc1_saved.data() + doc1_saved.size());
    std::string str_2(doc2_saved.data(), doc2_saved.data() + doc2_saved.size());

    ASSERT_TRUE(str_1 == str_2);
}

TEST(XmlElementTest, SpecialCharacters) {
    deep::core::result::stack rs;
    deep::launcher::global_initialize(rs);
    ASSERT_TRUE(rs.has_succedded());

    deep::core::byte_array xml = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><env><test>&amp; &lt; &#x10001;</test><texi>a</texi></env>";

    deep::xml::document doc = deep::xml::document::load(xml, rs);
    ASSERT_TRUE(rs.has_succedded());

    deep::core::byte_array xml_saved = deep::xml::document::save(doc, rs);
    ASSERT_TRUE(rs.has_succedded());

    std::string str1(xml_saved.data(), xml_saved.data() + xml_saved.size());
    std::string str2(xml.data(), xml.data() + xml.size());

    std::cout << "Padrão: " << str2 << std::endl;
    std::cout << "Montado: " << str1 << std::endl;

    ASSERT_TRUE(str1 == str2);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
