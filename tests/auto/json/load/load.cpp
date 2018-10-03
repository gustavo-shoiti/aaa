#include "deep/json/document.hpp"

#include "gtest/gtest.h"

TEST(JsonLoadTest, RetornoEsperado) {
    deep::core::result::stack rs;
//        deep::json::document doc = deep::json::document::load("{\"abc\":45,\"ere\":[{\"re\":\"olar\",\"de\":\"blz\",\"tr\":false}]}", rs);
    std::string a = R"TE({
                    "version": "v1",
                    "kind": "WebServicesReceita",
                    "web_servers": [
                        {
                            "nome": "SVC-RS",
                            "servicos": [
                                {
                                    "tipo": "Consulta",
                                    "modelo": 55,
                                    "versao": "3.10",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/NfeConsulta/NfeConsulta2.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeConsulta2/nfeConsultaNF2",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeConsulta2",
                                        "workarounds": {
                                            "prefixo_namespace": "",
                                            "envia_namespace_no_cabecalho": "sem_namespace"
                                        }
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/NfeConsulta/NfeConsulta2.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeConsulta2/nfeConsultaNF2",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeConsulta2",
                                        "workarounds": {
                                            "prefixo_namespace": "rec",
                                            "envia_namespace_no_cabecalho": "com_namespace"
                                        }
                                    }
                                },
                                {
                                    "tipo": "Evento",
                                    "modelo": 55,
                                    "versao": "3.10",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/RecepcaoEvento/nfeRecepcaoEvento",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/RecepcaoEvento",
                                        "workarounds": {
                                            "prefixo_namespace": "",
                                            "envia_namespace_no_cabecalho": "sem_namespace"
                                        }
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/RecepcaoEvento/nfeRecepcaoEvento",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/RecepcaoEvento",
                                        "workarounds": {
                                            "prefixo_namespace": "rec",
                                            "envia_namespace_no_cabecalho": "com_namespace"
                                        }
                                    }
                                },
                                {
                                    "tipo": "Inutilização",
                                    "modelo": 55,
                                    "versao": "3.10",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/nfeinutilizacao/nfeinutilizacao2.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeInutilizacao2/nfeInutilizacaoNF2",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeInutilizacao2",
                                        "workarounds": {
                                            "prefixo_namespace": "",
                                            "envia_namespace_no_cabecalho": "sem_namespace"
                                        }
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/nfeinutilizacao/nfeinutilizacao2.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeInutilizacao2/nfeInutilizacaoNF2",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeInutilizacao2",
                                        "workarounds": {
                                            "prefixo_namespace": "rec",
                                            "envia_namespace_no_cabecalho": "com_namespace"
                                        }
                                    }
                                },
                                {
                                    "tipo": "Status",
                                    "modelo": 55,
                                    "versao": "3.10",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/NfeStatusServico/NfeStatusServico2.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeStatusServico2/nfeStatusServicoNF2",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeStatusServico2",
                                        "workarounds": {
                                            "prefixo_namespace": "",
                                            "envia_namespace_no_cabecalho": "sem_namespace"
                                        }
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/NfeStatusServico/NfeStatusServico2.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeStatusServico2/nfeStatusServicoNF2",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeStatusServico2",
                                        "workarounds": {
                                            "prefixo_namespace": "rec",
                                            "envia_namespace_no_cabecalho": "com_namespace"
                                        }
                                    }
                                },
                                {
                                    "tipo": "Autorização",
                                    "modelo": 55,
                                    "versao": "3.10",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/NfeAutorizacao/NFeAutorizacao.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeAutorizacao/nfeAutorizacaoLote",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeAutorizacao",
                                        "workarounds": {
                                            "prefixo_namespace": "",
                                            "envia_namespace_no_cabecalho": "sem_namespace"
                                        }
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/NfeAutorizacao/NFeAutorizacao.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeAutorizacao/nfeAutorizacaoLote",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeAutorizacao",
                                        "workarounds": {
                                            "prefixo_namespace": "rec",
                                            "envia_namespace_no_cabecalho": "com_namespace"
                                        }
                                    }
                                },
                                {
                                    "tipo": "RetAutorização",
                                    "modelo": 55,
                                    "versao": "3.10",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/NfeRetAutorizacao/NFeRetAutorizacao.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeRetAutorizacao/nfeRetAutorizacaoLote",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeRetAutorizacao",
                                        "workarounds": {
                                            "prefixo_namespace": "",
                                            "envia_namespace_no_cabecalho": "sem_namespace"
                                        }
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/NfeRetAutorizacao/NFeRetAutorizacao.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeRetAutorizacao/nfeRetAutorizacaoLote",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NfeRetAutorizacao",
                                        "workarounds": {
                                            "prefixo_namespace": "rec",
                                            "envia_namespace_no_cabecalho": "com_namespace"
                                        }
                                    }
                                },
                                {
                                    "tipo": "Consulta",
                                    "modelo": 55,
                                    "versao": "4.00",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/NfeConsulta/NfeConsulta4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeConsultaProtocolo4/nfeConsultaNF",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeConsultaProtocolo4"
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/NfeConsulta/NfeConsulta4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeConsultaProtocolo4/nfeConsultaNF",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeConsultaProtocolo4"
                                    }
                                },
                                {
                                    "tipo": "Evento",
                                    "modelo": 55,
                                    "versao": "4.00",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeRecepcaoEvento4/nfeRecepcaoEvento",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeRecepcaoEvento4"
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento4.asmx",
                                        "action": "https://nfe.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento4.asmx",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeRecepcaoEvento4"
                                    }
                                },
                                {
                                    "tipo": "Inutilização",
                                    "modelo": 55,
                                    "versao": "4.00",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/nfeinutilizacao/nfeinutilizacao4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeInutilizacao4/nfeInutilizacaoNF",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeInutilizacao4"
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/nfeinutilizacao/nfeinutilizacao4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeInutilizacao4/nfeInutilizacaoNF",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeInutilizacao4"
                                    }
                                },
                                {
                                    "tipo": "Status",
                                    "modelo": 55,
                                    "versao": "4.00",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/NfeStatusServico/NfeStatusServico4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeStatusServico4/nfeStatusServicoNF",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeStatusServico4"
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/NfeStatusServico/NfeStatusServico4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeStatusServico4/nfeStatusServicoNF",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeStatusServico4"
                                    }
                                },
                                {
                                    "tipo": "Autorização",
                                    "modelo": 55,
                                    "versao": "4.00",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/NfeAutorizacao/NFeAutorizacao4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4/nfeAutorizacaoLote",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4"
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/NfeAutorizacao/NFeAutorizacao4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4/nfeAutorizacaoLote",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4"
                                    }
                                },
                                {
                                    "tipo": "RetAutorização",
                                    "modelo": 55,
                                    "versao": "4.00",
                                    "homologacao": {
                                        "endpoint": "https://nfe-homologacao.svrs.rs.gov.br/ws/NfeRetAutorizacao/NFeRetAutorizacao4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeRetAutorizacao4/nfeRetAutorizacaoLote",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeRetAutorizacao4"
                                    },
                                    "producao": {
                                        "endpoint": "https://nfe.svrs.rs.gov.br/ws/NfeRetAutorizacao/NFeRetAutorizacao4.asmx",
                                        "action": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeRetAutorizacao4/nfeRetAutorizacaoLote",
                                        "namespace": "http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4"
                                    }
                                }
                            ]
                        }
                    ]
                }
)TE";
    deep::core::byte_array rrx(a.begin(), a.end());
    deep::json::document doc = deep::json::document::load(rrx, rs);

//    deep::json::value value = doc.get_value();
//    if (!value.is_object()) {
//    }

//    deep::json::object obj = value.as_object();
//    deep::json::object::iterator obj_iterator = obj.find("a");
//    if (obj_iterator == obj.end()) {
//    }

//    deep::json::value value_T = obj_iterator->get_value();
//    if (!value_T.is_number()) {
//    }

//    if (!value.is_array()) {
//    }

//    deep::json::array array = value.as_array();
//    deep::json::array::iterator array_it = array.begin();
//    if (array_it == array.end()) {
//    }

//    deep::json::value value_T = array_it.operator*();

//    unsigned int integer = 0;
//    if (value_T.as_number().is_ullint())
//        integer = value_T.as_number().get_uint();

//    EXPECT_EQ(5, integer);

    deep::core::byte_array rre = deep::json::document::save(doc, rs);

//    deep::core::byte_array qwe;
//    qwe.insert(qwe.end(), R"TE({"a":5})TE");
//    std::string w(qwe.begin(), qwe.end());
//    deep::core::byte_array rre = deep::json::document::save(doc, rs);

//    EXPECT_FALSE(rs.has_failed());
//    //    EXPECT_EQ("A", rs.get_message());

    std::string x(R"!({"version":"v1","kind":"WebServicesReceita","web_servers":[{"nome":"SVC-RS","servicos":[{"tipo":"Consulta","modelo":55,"versao":"3.10","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/NfeConsulta/NfeConsulta2.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeConsulta2/nfeConsultaNF2","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeConsulta2","workarounds":{"prefixo_namespace":"","envia_namespace_no_cabecalho":"sem_namespace"}},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/NfeConsulta/NfeConsulta2.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeConsulta2/nfeConsultaNF2","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeConsulta2","workarounds":{"prefixo_namespace":"rec","envia_namespace_no_cabecalho":"com_namespace"}}},{"tipo":"Evento","modelo":55,"versao":"3.10","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/RecepcaoEvento/nfeRecepcaoEvento","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/RecepcaoEvento","workarounds":{"prefixo_namespace":"","envia_namespace_no_cabecalho":"sem_namespace"}},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/RecepcaoEvento/nfeRecepcaoEvento","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/RecepcaoEvento","workarounds":{"prefixo_namespace":"rec","envia_namespace_no_cabecalho":"com_namespace"}}},{"tipo":"Inutilização","modelo":55,"versao":"3.10","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/nfeinutilizacao/nfeinutilizacao2.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeInutilizacao2/nfeInutilizacaoNF2","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeInutilizacao2","workarounds":{"prefixo_namespace":"","envia_namespace_no_cabecalho":"sem_namespace"}},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/nfeinutilizacao/nfeinutilizacao2.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeInutilizacao2/nfeInutilizacaoNF2","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeInutilizacao2","workarounds":{"prefixo_namespace":"rec","envia_namespace_no_cabecalho":"com_namespace"}}},{"tipo":"Status","modelo":55,"versao":"3.10","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/NfeStatusServico/NfeStatusServico2.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeStatusServico2/nfeStatusServicoNF2","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeStatusServico2","workarounds":{"prefixo_namespace":"","envia_namespace_no_cabecalho":"sem_namespace"}},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/NfeStatusServico/NfeStatusServico2.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeStatusServico2/nfeStatusServicoNF2","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeStatusServico2","workarounds":{"prefixo_namespace":"rec","envia_namespace_no_cabecalho":"com_namespace"}}},{"tipo":"Autorização","modelo":55,"versao":"3.10","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/NfeAutorizacao/NFeAutorizacao.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeAutorizacao/nfeAutorizacaoLote","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeAutorizacao","workarounds":{"prefixo_namespace":"","envia_namespace_no_cabecalho":"sem_namespace"}},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/NfeAutorizacao/NFeAutorizacao.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeAutorizacao/nfeAutorizacaoLote","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeAutorizacao","workarounds":{"prefixo_namespace":"rec","envia_namespace_no_cabecalho":"com_namespace"}}},{"tipo":"RetAutorização","modelo":55,"versao":"3.10","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/NfeRetAutorizacao/NFeRetAutorizacao.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeRetAutorizacao/nfeRetAutorizacaoLote","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeRetAutorizacao","workarounds":{"prefixo_namespace":"","envia_namespace_no_cabecalho":"sem_namespace"}},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/NfeRetAutorizacao/NFeRetAutorizacao.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeRetAutorizacao/nfeRetAutorizacaoLote","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NfeRetAutorizacao","workarounds":{"prefixo_namespace":"rec","envia_namespace_no_cabecalho":"com_namespace"}}},{"tipo":"Consulta","modelo":55,"versao":"4.00","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/NfeConsulta/NfeConsulta4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeConsultaProtocolo4/nfeConsultaNF","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeConsultaProtocolo4"},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/NfeConsulta/NfeConsulta4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeConsultaProtocolo4/nfeConsultaNF","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeConsultaProtocolo4"}},{"tipo":"Evento","modelo":55,"versao":"4.00","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeRecepcaoEvento4/nfeRecepcaoEvento","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeRecepcaoEvento4"},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento4.asmx","action":"https://nfe.svrs.rs.gov.br/ws/recepcaoevento/recepcaoevento4.asmx","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeRecepcaoEvento4"}},{"tipo":"Inutilização","modelo":55,"versao":"4.00","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/nfeinutilizacao/nfeinutilizacao4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeInutilizacao4/nfeInutilizacaoNF","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeInutilizacao4"},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/nfeinutilizacao/nfeinutilizacao4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeInutilizacao4/nfeInutilizacaoNF","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeInutilizacao4"}},{"tipo":"Status","modelo":55,"versao":"4.00","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/NfeStatusServico/NfeStatusServico4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeStatusServico4/nfeStatusServicoNF","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeStatusServico4"},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/NfeStatusServico/NfeStatusServico4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeStatusServico4/nfeStatusServicoNF","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeStatusServico4"}},{"tipo":"Autorização","modelo":55,"versao":"4.00","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/NfeAutorizacao/NFeAutorizacao4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4/nfeAutorizacaoLote","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4"},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/NfeAutorizacao/NFeAutorizacao4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4/nfeAutorizacaoLote","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4"}},{"tipo":"RetAutorização","modelo":55,"versao":"4.00","homologacao":{"endpoint":"https://nfe-homologacao.svrs.rs.gov.br/ws/NfeRetAutorizacao/NFeRetAutorizacao4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeRetAutorizacao4/nfeRetAutorizacaoLote","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeRetAutorizacao4"},"producao":{"endpoint":"https://nfe.svrs.rs.gov.br/ws/NfeRetAutorizacao/NFeRetAutorizacao4.asmx","action":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeRetAutorizacao4/nfeRetAutorizacaoLote","namespace":"http://www.portalfiscal.inf.br/nfe/wsdl/NFeAutorizacao4"}}]}]})!");
    std::string w(rre.begin(), rre.end());

    EXPECT_EQ(w, x);
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
