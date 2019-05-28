#include "deep/xml/element.hpp"
#include "deep/xml/node.hpp"
#include "deep/xml/result_category.hpp"
#include "deep/xml/detail/element_data.hpp"
#include "deep/xml/detail/namespace_data.hpp"
#include "deep/xml/detail/attribute_data.hpp"
#include "deep/xml/detail/save_element.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <algorithm>
#include <unordered_set>

namespace {

class deep_xml_cyclic_copy_detector
{
public:
    explicit deep_xml_cyclic_copy_detector(const deep::xml::element *ptr)
        : element_ptr_(ptr),
          list_iterator_(deep_xml_cyclic_copy_detector::detector_list_.end())
    {
        if(deep_xml_cyclic_copy_detector::element_is_already_being_copied(ptr)) {
            deep::core::show_message_and_exit("XML element cyclic copy detected!", 1);
        } else {
            this->list_iterator_ = deep_xml_cyclic_copy_detector::detector_list_.insert(deep_xml_cyclic_copy_detector::detector_list_.end(), this);
        }
    }

    deep_xml_cyclic_copy_detector(deep_xml_cyclic_copy_detector &&) = delete;
    deep_xml_cyclic_copy_detector(const deep_xml_cyclic_copy_detector &) = delete;

    ~deep_xml_cyclic_copy_detector() {
        if(this->list_iterator_ != deep_xml_cyclic_copy_detector::detector_list_.end())
            deep_xml_cyclic_copy_detector::detector_list_.erase(this->list_iterator_);
    }

    deep_xml_cyclic_copy_detector &operator=(deep_xml_cyclic_copy_detector &&) = delete;
    deep_xml_cyclic_copy_detector &operator=(const deep_xml_cyclic_copy_detector &) = delete;

private:
    static bool element_is_already_being_copied(const deep::xml::element *ptr) {
        for(auto &d : deep_xml_cyclic_copy_detector::detector_list_) {
            if(d->element_ptr_ == ptr)
                return true;
        }

        return false;
    }

    const deep::xml::element * const element_ptr_;
    deep::core::double_linked_list<deep_xml_cyclic_copy_detector *>::iterator list_iterator_;
    static thread_local deep::core::double_linked_list<deep_xml_cyclic_copy_detector *> detector_list_;
};

}

thread_local deep::core::double_linked_list<deep_xml_cyclic_copy_detector *> deep_xml_cyclic_copy_detector::detector_list_;

deep::xml::element::element(const std::string &name)
    : impl_(deep::core::in_place_t(), this, name)
{
}

deep::xml::element::element(const std::string &name, const deep::xml::text &child)
    : impl_(deep::core::in_place_t(), this, name)
{
    this->append_node(child);
}

deep::xml::element::element(const std::string &name, const deep::xml::cdata_section &child)
    : impl_(deep::core::in_place_t(), this, name)
{
    this->append_node(child);
}

deep::xml::element::element(const deep::xml::element &other)
    : element(other, nullptr)
{
}

deep::xml::element::~element()
{
    deep::xml::detail::element_data &temp = *this->impl_;
    temp.name_ = temp.name_;
    this->impl_->child_nodes_.clear();
    this->impl_->attributes_.clear();

    if(this->impl_->associated_namespace_ != nullptr && this->impl_->associated_namespace_->get_parent_element() == this)
        this->impl_->associated_namespace_ = nullptr;

    this->impl_->declared_namespaces_.clear();
}

std::string deep::xml::element::get_name() const
{
    return this->impl_->name_;
}

void deep::xml::element::set_name(const std::string &name)
{
    this->impl_->name_ = name;
}

/* O método deep::xml::element::get_contents() deve retornar um string com
 * o conteúdo dentro do element, ou seja, para o xml abaixo:
 * <pessoa>
 *   <nome>
 *     <primeiro>alisson</primeiro>
 *   </nome>
 * </pessoa>
 *
 * o get_contents() no element 'pessoa', deve retornar:
 * <nome>
 *   <primeiro>alisson</primeiro>
 * </nome>
 */
std::string deep::xml::element::get_contents() const
{
    std::string contents;

    for(decltype(auto) node : this->impl_->child_nodes_) {
        if(node.get_type() == deep::xml::node_type::text) {
            contents += node.as_text()->get_contents();
        } else if(node.get_type() == deep::xml::node_type::cdata_section) {
            contents += node.as_cdata_section()->get_contents();
        } else if(node.get_type() == deep::xml::node_type::element) {
            deep::core::result::stack ignored_rs;
            contents += deep::xml::detail::deep_xml_save_element(*node.as_element(), ignored_rs);
            if (ignored_rs.has_failed())
                return {};

        } else {
            deep::core::show_message_and_exit("BUG FOUND! Valor nao identificado para o enum 'deep::xml::node_type'", 1);
        }
    }

    return contents;
}

void deep::xml::element::set_contents(const deep::xml::text &text)
{
    this->impl_->child_nodes_.clear();
    this->append_node(text);
}

void deep::xml::element::set_contents(const deep::xml::cdata_section &cdata)
{
    this->impl_->child_nodes_.clear();
    this->append_node(cdata);
}

deep::xml::element *deep::xml::element::get_parent_element() noexcept
{
    return this->impl_->parent_element_;
}

const deep::xml::element *deep::xml::element::get_parent_element() const noexcept
{
    return this->impl_->parent_element_;
}

deep::xml::mutable_namespace_range deep::xml::element::get_namespace_range() & noexcept
{
    return deep::xml::mutable_namespace_range(*this->impl_);
}

deep::xml::const_namespace_range deep::xml::element::get_namespace_range() const & noexcept
{
    return deep::xml::const_namespace_range(*this->impl_);
}

deep::xml::namespace_id *deep::xml::element::append_namespace(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    return this->impl_->append_namespace(ns, rs);
}

deep::xml::namespace_id *deep::xml::element::prepend_namespace(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    return this->impl_->prepend_namespace(ns, rs);
}

deep::xml::namespace_id *deep::xml::element::find_namespace(const std::string &prefix)
{
    auto it = this->impl_->find_namespace(prefix);

    if(it != this->impl_->get_namespace_end())
        return &*it;

    return nullptr;
}

const deep::xml::namespace_id *deep::xml::element::find_namespace(const std::string &prefix) const
{
    auto it = this->impl_->find_namespace(prefix);

    if(it != this->impl_->get_namespace_end())
        return &*it;

    return nullptr;
}

deep::xml::namespace_id *deep::xml::element::find_visible_namespace(const std::string &prefix)
{
    deep::xml::namespace_id *ns = this->find_namespace(prefix);

    if(ns == nullptr && this->impl_->parent_element_ != nullptr)
        return this->impl_->parent_element_->find_visible_namespace(prefix);

    return ns;
}

const deep::xml::namespace_id *deep::xml::element::find_visible_namespace(const std::string &prefix) const
{
    const deep::xml::namespace_id *ns = this->find_namespace(prefix);

    if(ns == nullptr && this->impl_->parent_element_ != nullptr)
        return this->impl_->parent_element_->find_visible_namespace(prefix);

    return ns;
}

deep::xml::namespace_id *deep::xml::element::find_default_namespace()
{
    return this->find_visible_namespace("");
}

const deep::xml::namespace_id *deep::xml::element::find_default_namespace() const
{
    return this->find_visible_namespace("");
}

void deep::xml::element::set_associated_namespace(const std::string &prefix, deep::core::result::stack &rs)
{
    deep::xml::namespace_id *ns = this->find_visible_namespace(prefix);

    if(ns == nullptr)
        rs.assign(deep::xml::tree_result_code::namespace_not_found_t(), prefix);
    else
        this->impl_->associated_namespace_ = ns;
}

void deep::xml::element::set_associated_namespace(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    deep::xml::namespace_id *best_ns = this->impl_->search_best_namespace_match(ns, rs);

    if(rs.has_failed()) {
        rs.reset();

        best_ns = this->append_namespace(ns, rs);

        if(rs.has_failed())
            return;
    }

    this->impl_->associated_namespace_ = best_ns;
}

deep::xml::namespace_id *deep::xml::element::get_associated_namespace() noexcept
{
    return this->impl_->associated_namespace_;
}

const deep::xml::namespace_id *deep::xml::element::get_associated_namespace() const noexcept
{
    return this->impl_->associated_namespace_;
}

deep::xml::mutable_attribute_range deep::xml::element::get_attribute_range() & noexcept
{
    return deep::xml::mutable_attribute_range(*this->impl_);
}

deep::xml::const_attribute_range deep::xml::element::get_attribute_range() const & noexcept
{
    return deep::xml::const_attribute_range(*this->impl_);
}

deep::xml::attribute *deep::xml::element::append_attribute(const deep::xml::attribute &attr, deep::core::result::stack &rs)
{
    return this->impl_->append_attribute(attr, rs);
}

deep::xml::attribute *deep::xml::element::prepend_attribute(const deep::xml::attribute &attr, deep::core::result::stack &rs)
{
    return this->impl_->prepend_attribute(attr, rs);
}

deep::xml::attribute *deep::xml::element::find_attribute(const std::string &name, const std::string &ns_prefix)
{
    auto it = this->impl_->find_attribute(name, ns_prefix);

    if(it != this->impl_->get_attribute_end())
        return &*it;

    return nullptr;
}

const deep::xml::attribute *deep::xml::element::find_attribute(const std::string &name, const std::string &ns_prefix) const
{
    auto it = this->impl_->find_attribute(name, ns_prefix);

    if(it != this->impl_->get_attribute_end())
        return &*it;

    return nullptr;
}

deep::xml::mutable_node_range deep::xml::element::get_node_range() & noexcept
{
    return deep::xml::mutable_node_range(*this->impl_);
}

deep::xml::const_node_range deep::xml::element::get_node_range() const & noexcept
{
    return deep::xml::const_node_range(*this->impl_);
}

deep::xml::text *deep::xml::element::append_node(deep::xml::text &&t)
{
    return this->impl_->append_node(std::move(t));
}

deep::xml::text *deep::xml::element::append_node(const deep::xml::text &t)
{
    return this->impl_->append_node(t);
}

deep::xml::cdata_section *deep::xml::element::append_node(deep::xml::cdata_section &&cdata)
{
    return this->impl_->append_node(std::move(cdata));
}

deep::xml::cdata_section *deep::xml::element::append_node(const deep::xml::cdata_section &cdata)
{
    return this->impl_->append_node(cdata);
}

deep::xml::element *deep::xml::element::append_node(const deep::xml::element &e)
{
    return this->impl_->append_node(e);
}

deep::xml::text *deep::xml::element::prepend_node(deep::xml::text &&t)
{
    return this->impl_->prepend_node(std::move(t));
}

deep::xml::text *deep::xml::element::prepend_node(const deep::xml::text &t)
{
    return this->impl_->prepend_node(t);
}

deep::xml::cdata_section *deep::xml::element::prepend_node(deep::xml::cdata_section &&cdata)
{
    return this->impl_->prepend_node(std::move(cdata));
}

deep::xml::cdata_section *deep::xml::element::prepend_node(const deep::xml::cdata_section &cdata)
{
    return this->impl_->prepend_node(cdata);
}

deep::xml::element *deep::xml::element::prepend_node(const deep::xml::element &e)
{
    return this->impl_->prepend_node(e);
}

deep::xml::element &deep::xml::element::operator=(const deep::xml::element &other)
{
    deep_xml_cyclic_copy_detector cyclic_detector(&other);

    this->impl_->assign(*other.impl_);
    return *this;
}

deep::xml::element::element(const deep::xml::element &other, deep::xml::element *parent)
    : impl_(deep::core::in_place_t(), this, other.impl_->name_)
{
    deep_xml_cyclic_copy_detector cyclic_detector(&other);

    this->impl_->parent_element_ = parent;
    this->impl_->assign(*other.impl_);
}

/*** data ***/
deep::xml::detail::element_data::element_data(deep::xml::element *el, const std::string &name)
    : name_(name),
      element_(el),
      parent_element_(nullptr),
      associated_namespace_(nullptr)
{
}

void deep::xml::detail::element_data::set_namespace_prefix(deep::xml::detail::namespace_data &ns_data, const std::string &prefix, deep::core::result::stack &rs)
{
    if(prefix == ns_data.prefix_)
        return;

    /*
    * FIXME: considere o XML abaixo
    *
    * <entidades xmlns="http://example.com/schemas/v1/database"
    *            xmlns:a="http://example.com/schemas/v2/cliente"
    *            xmlns:e2="http://example.com/schemas/v2/endereco"
    *            xmlns:outro_e="http://example.com/schemas/v1/endereco"
    *            xmlns:u="http://example.com/schemas/v1/dummy">
    *     <a:cliente xmlns:e="http://example.com/schemas/v1/endereco">
    *         <a:nome>Jaum</a:nome>
    *         <e:endereco e2:tipo="comercial">
    *             <e:logradouro>Rua Ashkdjadhjdask</e:logradouro>
    *             <outro_e:numero>13654361416413435330546450456405</outro_e:numero>
    *             <e2:ponto_referencia>Perto daquele lugar<e2:ponto_referencia>
    *         </e:endereco>
    *     </a:cliente>
    * </entidades>
    *
    * 1. O prefixo do namespace 'a' não pode ser alterado para 'e2', 'outro_e', 'u' ou '' (default)
    *    porque eles já estão declarados no mesmo elemento.
    *
    * 2. Esta função NÃO PODE permitir alterar o prefixo de 'e2' para 'e' (ou vice-versa) porque o elemento
    *    'e2:ponto_referencia' e o atributo 'e2:tipo' passaria a pertencer ao namespace errado.
    *
    * 3. Está função TEM QUE permitir alterar o prefixo de 'u' para 'e' (ou vice-versa) porque
    *    o XML continuará válido já que nehum atributo ou elemento vai passar a ter o namespace errado.
    *
    * 4. Se o prefixo do namespace 'e' for renomeado para 'outro_e' o XML vai continuar válido, neste caso esta função tem que
    *    atualizar o namespace associado do elemento 'outro_e:numero'. Em um momento posterior, se o namespace 'outro_e'
    *    (declarado no elemento 'cadastro') for alterado, o elemento 'outro_e:numero' não vai sofrer nenhuma alteração.
    *
    * 5. Se o prefixo do namespace 'outro_e' for alterado para 'e' o XML vai continuar válido e o namespace associado
    *    ao elemento 'outro_e:numero' tem que ser atualizado para apontar para o namespace 'e' declarado no
    *    elemento 'a:cliente'.
    *
    * 6. Se o novo prefixo passar por todas as validações acima e transformar o namespace em um namespace padrão,
    *    todos os elementos e atributos filhos (incluindo o elemento atual e seus atributos) que não possuirem um
    *    namespace associado TEM QUE ser associados ao novo namespace padrão.
    */

    /* 1. Verifica se já existe um namespace com o mesmo prefixo declarado no elemento */
    for(auto &ns : this->declared_namespaces_) {
        if(ns.get_prefix() == ns_data.prefix_)
            continue;

        if(ns.get_prefix() == prefix) {
            rs.assign(deep::xml::tree_result_code::namespace_already_exists_t(), ns);
            return;
        }
    }

    /* 2, 3 e 4.  */
    auto ns_is_used_impl = [](auto &&self, const deep::xml::element &e, const std::string &prefix) -> bool
    {
        if(e.get_associated_namespace() != nullptr && e.get_associated_namespace()->get_prefix() == prefix)
            return true;

        for(decltype(auto) child : e.get_node_range()) {
            if(child.get_type() == deep::xml::node_type::element) {
                if(self(self, *child.as_element(), prefix)) {
                    return true;
                }
            }
        }

        return false;
    };

    auto ns_is_used = [&ns_is_used_impl](const deep::xml::element &e, const std::string &prefix) -> bool
    {
        return ns_is_used_impl(ns_is_used_impl, e, prefix);
    };

    std::vector<deep::xml::element*> elements_to_change_associated_ns;

    for(decltype(auto) node : this->child_nodes_) {
        if(node.get_type() == deep::xml::node_type::element) {
            for(decltype(auto) ns : node.as_element()->get_namespace_range()) {
                if(ns.get_prefix() == prefix && ns_is_used(*node.as_element(), ns_data.prefix_)) {
                    rs.assign(deep::xml::tree_result_code::namespace_in_use_t(), ns);
                    return;
                }
            }

            if(ns_is_used(*node.as_element(), prefix))
                elements_to_change_associated_ns.push_back(node.as_element());
        }
    }

    auto change_namespace_if_impl = [&rs](auto &&self, deep::xml::element &e, const std::string &ns, auto &&is_true) -> void
    {
        if(e.get_associated_namespace() != nullptr && is_true(e.get_associated_namespace()->get_prefix())) {
            e.set_associated_namespace(ns, rs);
            if(rs.has_failed())
                return;
        }

        for(decltype(auto) child : e.get_node_range())
            if(child.get_type() == deep::xml::node_type::element)
                self(self, *child.as_element(), ns, is_true);
    };

    auto change_namespace_if = [&change_namespace_if_impl](deep::xml::element &e, const std::string &ns, auto &&is_true) -> void
    {
        change_namespace_if_impl(change_namespace_if_impl, e, ns, is_true);
    };

    std::string old_prefix = ns_data.prefix_;
    ns_data.prefix_ = prefix;

    for(deep::xml::element * e : elements_to_change_associated_ns) {
        change_namespace_if(*e, ns_data.prefix_, [&old_prefix](const std::string &p) -> bool { return p == old_prefix; });
    }
}

std::size_t deep::xml::detail::element_data::get_namespace_count() const noexcept
{
    return this->declared_namespaces_.size();
}

deep::core::basic_double_linked_list<deep::xml::namespace_id>::iterator deep::xml::detail::element_data::get_namespace_begin() noexcept
{
    return this->declared_namespaces_.begin();
}

deep::core::basic_double_linked_list<deep::xml::namespace_id>::const_iterator deep::xml::detail::element_data::get_namespace_begin() const noexcept
{
    return this->declared_namespaces_.begin();
}

deep::core::basic_double_linked_list<deep::xml::namespace_id>::iterator deep::xml::detail::element_data::get_namespace_end() noexcept
{
    return this->declared_namespaces_.end();
}

deep::core::basic_double_linked_list<deep::xml::namespace_id>::const_iterator deep::xml::detail::element_data::get_namespace_end() const noexcept
{
    return this->declared_namespaces_.end();
}

deep::core::basic_double_linked_list<deep::xml::namespace_id>::iterator deep::xml::detail::element_data::find_namespace(const std::string &prefix)
{
    return std::find_if(this->declared_namespaces_.begin(),
                        this->declared_namespaces_.end(),
                        [&prefix](const deep::xml::namespace_id &ns) {
                            return ns.get_prefix() == prefix;
                        });
}

deep::core::basic_double_linked_list<deep::xml::namespace_id>::const_iterator deep::xml::detail::element_data::find_namespace(const std::string &prefix) const
{
    return std::find_if(this->declared_namespaces_.begin(),
                        this->declared_namespaces_.end(),
                        [&prefix](const deep::xml::namespace_id &ns) {
                            return ns.get_prefix() == prefix;
    });
}

deep::xml::namespace_id *deep::xml::detail::element_data::append_namespace(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    auto it = this->insert_namespace(this->get_namespace_end(), ns, rs);

    if(rs.has_failed())
        return nullptr;

    return &*it;
}

deep::xml::namespace_id *deep::xml::detail::element_data::prepend_namespace(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    auto it = this->insert_namespace(this->get_namespace_begin(), ns, rs);

    if(rs.has_failed())
        return nullptr;

    return &*it;
}

deep::core::basic_double_linked_list<deep::xml::namespace_id>::iterator deep::xml::detail::element_data::insert_namespace(
        deep::core::basic_double_linked_list<deep::xml::namespace_id>::const_iterator pos,
        const deep::xml::namespace_id &ns,
        deep::core::result::stack &rs)
{
    /*
    * FIXME: considere o xml abaixo
    *
    * <entidades xmlns="http://example.com/schemas/v1/database"
    *            xmlns:a="http://example.com/schemas/v2/cliente"
    *            xmlns:e2="http://example.com/schemas/v2/endereco"
    *            xmlns:outro_e="http://example.com/schemas/v1/endereco"
    *            xmlns:u="http://example.com/schemas/v1/dummy">
    *     <a:cliente xmlns:e="http://example.com/schemas/v1/endereco">
    *         <a:nome>Jaum</a:nome>
    *         <e:endereco e2:tipo="comercial">
    *             <e:logradouro>Rua Ashkdjadhjdask</e:logradouro>
    *             <outro_e:numero>13654361416413435330546450456405</outro_e:numero>
    *             <e2:ponto_referencia>Perto daquele lugar<e2:ponto_referencia>
    *         </e:endereco>
    *     </a:cliente>
    * </entidades>
    *
    * 1. Não pode ser permitido inserir um namespace com o prefixo 'a', 'e2', 'outro_e', 'u' ou '' (default) no elemento
    *    'entidades' porque eles já estão declarados no elemento.
    *
    * 2. Não pode ser permitido inserir um namespace com o prefixo 'e' no elemento 'e:endereco' caso
    *    o novo namespace tenha uma URI diferente da que está definida no namespace 'e' (declarado no elemento
    *    'a:cliente') porque tanto o próprio elemento 'e:endereco' quanto o elemento 'e:logradouro' utilizam
    *    o namespace. Se a URI for igual, o novo namespace deve ser inserido e todas as referências necessárias
    *    (elemento atual e seus atributos e todos os elementos filhos e seus atributos) que apontavam
    *    para o antigo namespace tem que ser atualizadas.
    *
    * 3. Esta função tem que permitir inserir um namespace com o prefixo 'a' no elemento 'e:endereco'
    *    (mesmo que a URI seja diferente) porque, diferente do item 2, esse namespace não vai sobrescrever
    *    nenhum outro namespace que esteja sendo utilizado.
    *
    * 4. Se namespace passar por todas as validações acima e for um namespace padrão, todos os elementos
    *    e atributos filhos (incluindo o elemento atual e seus atributos) que não possuirem um namespace
    *    associado TEM QUE ser associados ao novo namespace inserido.
    */

    /* 1. Verifica se o novo namespace vai esconder algum namespace que já está sendo utilizado */
    deep::xml::namespace_id *current_visible_ns = this->element_->find_visible_namespace(ns.get_prefix());
    std::vector<deep::xml::attribute *> attributes_to_update;
    std::vector<deep::xml::element *> elements_to_update;

    if(current_visible_ns != nullptr) {
        if(this->element_ == current_visible_ns->get_parent_element()) {
            if(current_visible_ns->get_uri() == ns.get_uri())
                rs.assign(deep::xml::tree_result_code::namespace_already_exists_t(), ns);
            else
                rs.assign(deep::xml::tree_result_code::namespace_mismatch_t(), ns, *current_visible_ns);

            return {};
        }

        this->collect_all_items_using_the_namespace_pointer(current_visible_ns, attributes_to_update, elements_to_update);

        if(!attributes_to_update.empty() && !elements_to_update.empty() && current_visible_ns->get_uri() != ns.get_uri()) {
            rs.assign(deep::xml::tree_result_code::namespace_mismatch_t(), ns, *current_visible_ns);
            return {};
        }
    } else {
        if(ns.is_default())
            this->collect_all_items_using_the_namespace_pointer(nullptr, attributes_to_update, elements_to_update);
    }

    /* 2. Insere o novo namespace */
    auto it = this->declared_namespaces_.insert(pos, ns);

    it->set_element_data(*this);

    /* 3. Atualiza todos os itens necessários */
    for(auto attr : attributes_to_update) {
        deep::core::result::stack attr_rs;

        attr->set_namespace(*it, attr_rs);

        if(attr_rs.has_failed()) {
            deep::core::show_message_and_exit(1, "BUG FOUND! Erro ao atribuir novo namespace para o atributo: %s", attr_rs.get_message());
        }
    }

    for(auto e : elements_to_update)
        e->impl_->associated_namespace_ = &*it;

    return it;
}

deep::core::basic_double_linked_list<deep::xml::namespace_id>::iterator deep::xml::detail::element_data::erase_namespace(
        deep::core::basic_double_linked_list<deep::xml::namespace_id>::const_iterator pos,
        deep::core::result::stack &rs)
{
    /*
    * FIXME: considere o xml abaixo
    *
    * <entidades xmlns="http://example.com/schemas/v1/database"
    *            xmlns:a="http://example.com/schemas/v2/cliente"
    *            xmlns:e2="http://example.com/schemas/v2/endereco"
    *            xmlns:e="http://example.com/schemas/v1/endereco"
    *            xmlns:u="http://example.com/schemas/v1/dummy",
    *            xmlns:outro_e="http://example.com/schemas/v1/endereco">
    *     <a:cliente xmlns:e="http://example.com/schemas/v1/endereco" xmlns:end_2="http://example.com/schemas/v2/endereco">
    *         <a:nome>Jaum</a:nome>
    *         <e:endereco e2:tipo="comercial" xmlns:outro_e="http://example.com/schemas/v3/endereco">
    *             <e:logradouro>Rua Ashkdjadhjdask</e:logradouro>
    *             <e:numero>13654361416413435330546450456405</e:numero>
    *             <end_2:ponto_referencia>Perto daquele lugar<end_2:ponto_referencia>
    *             <outro_e:observacao>Veja bem...</outro_e:observacao>
    *         </e:endereco>
    *     </a:cliente>
    * </entidades>
    *
    * 1. O namespace '' (default), 'a' e 'e2' NÃO podem ser removidos porque eles estão sendo utilizados
    *
    * 2. O namespace 'e' declarado no elemento 'a:cliente' pode ser removido porque o namespace 'e' do
    *    elemento 'entidades' vai se tornar visível. Neste caso os namespaces dos elementos 'e:endereco',
    *    'e:logradouro' e 'e:numero' tem que ser atualizados para apontar para o novo namespace (se houvesse
    *    algum atributo, ele também teria que ser atualizado)
    *
    * 3. O namespace 'end_2' declarado no elemento 'a:cliente' pode ser removido porque é possível atualizar o
    *    namespace do elemento 'end_2:ponto_referencia' para o namespace 'e2' declarado no elemento 'entidades'
    *
    * 4. O namespace 'outro_e' declarado no elemento 'e:endereco' NÃO pode ser removido porque não existe mais nenhum
    *    namespace visível com a mesma URI disponível e ele está sendo utilizado pelo elemento 'outro_e:observacao'
    */

    /*** FIXME: Substituir todas essas verificações pelas verificações descritas acima ***/
    if(this->namespace_pointer_is_being_used(&*pos)) {
        rs.assign(deep::xml::tree_result_code::namespace_in_use_t(), *pos);
        return {};
    }
    /*** ***/

    return this->declared_namespaces_.erase(pos);
}

void deep::xml::detail::element_data::set_attribute_name(deep::xml::detail::attribute_data &attr_data, const std::string &name, deep::core::result::stack &rs)
{
    this->update_attribute_info(attr_data, name, nullptr, rs);
}

void deep::xml::detail::element_data::set_attribute_namespace(deep::xml::detail::attribute_data &attr_data, const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    this->update_attribute_info(attr_data, attr_data.name_, &ns, rs);
}

void deep::xml::detail::element_data::set_attribute_name_and_namespace(deep::xml::detail::attribute_data &attr_data,
                                                                       const std::string &name,
                                                                       const deep::xml::namespace_id &ns,
                                                                       deep::core::result::stack &rs)
{
    this->update_attribute_info(attr_data, name, &ns, rs);
}

std::size_t deep::xml::detail::element_data::get_attribute_count() const noexcept
{
    return this->attributes_.size();
}

deep::core::basic_double_linked_list<deep::xml::attribute>::iterator deep::xml::detail::element_data::get_attribute_begin() noexcept
{
    return this->attributes_.begin();
}

deep::core::basic_double_linked_list<deep::xml::attribute>::const_iterator deep::xml::detail::element_data::get_attribute_begin() const noexcept
{
    return this->attributes_.begin();
}

deep::core::basic_double_linked_list<deep::xml::attribute>::iterator deep::xml::detail::element_data::get_attribute_end() noexcept
{
    return this->attributes_.end();
}

deep::core::basic_double_linked_list<deep::xml::attribute>::const_iterator deep::xml::detail::element_data::get_attribute_end() const noexcept
{
    return this->attributes_.end();
}

deep::core::basic_double_linked_list<deep::xml::attribute>::iterator deep::xml::detail::element_data::find_attribute(const std::string &name, const std::string &ns_prefix)
{
    return std::find_if(this->attributes_.begin(),
                        this->attributes_.end(),
                        [&name, &ns_prefix](const deep::xml::attribute &attr) {
                            if(attr.get_name() != name)
                                return false;

                            const deep::xml::namespace_id * const attr_ns = attr.get_namespace();

                            if(attr_ns == nullptr && ns_prefix.empty())
                                return true;

                            return attr_ns != nullptr && attr_ns->get_prefix() == ns_prefix;
                        });
}

deep::core::basic_double_linked_list<deep::xml::attribute>::const_iterator deep::xml::detail::element_data::find_attribute(const std::string &name, const std::string &ns_prefix) const
{
    return std::find_if(this->attributes_.begin(),
                        this->attributes_.end(),
                        [&name, &ns_prefix](const deep::xml::attribute &attr) {
                            if(attr.get_name() != name)
                                return false;

                            const deep::xml::namespace_id * const attr_ns = attr.get_namespace();

                            if(attr_ns == nullptr && ns_prefix.empty())
                                return true;

                            return attr_ns != nullptr && attr_ns->get_prefix() == ns_prefix;
                        });
}

deep::xml::attribute *deep::xml::detail::element_data::append_attribute(const deep::xml::attribute &attr, deep::core::result::stack &rs)
{
    auto it = this->insert_attribute(this->get_attribute_end(), attr, rs);

    if(rs.has_succedded())
        return &*it;

    return nullptr;
}

deep::xml::attribute *deep::xml::detail::element_data::prepend_attribute(const deep::xml::attribute &attr, deep::core::result::stack &rs)
{
    auto it = this->insert_attribute(this->get_attribute_begin(), attr, rs);

    if(rs.has_succedded())
        return &*it;

    return nullptr;
}

deep::core::basic_double_linked_list<deep::xml::attribute>::iterator deep::xml::detail::element_data::insert_attribute(
        deep::core::basic_double_linked_list<deep::xml::attribute>::const_iterator pos,
        const deep::xml::attribute &attr,
        deep::core::result::stack &rs)
{
    /* 1. Valida o namespace do novo atributo */
    const deep::xml::namespace_id * const new_attr_ns = attr.get_namespace();
    deep::xml::namespace_id *ns_found = nullptr;

    if(new_attr_ns != nullptr) {
        deep::core::result::stack match_rs;

        ns_found = this->search_best_namespace_match(*new_attr_ns, match_rs);

        if(match_rs == deep::xml::tree_result_code::namespace_not_found_t()) {
            ns_found = nullptr;
        } else if(match_rs.has_failed()) {
            rs = match_rs;
            return {};
        }
    }

    /* 2. Verifica já não existe um atributo com o mesmo nome+prefixo declarado */
    auto should_insert_the_new_ns = [&]() -> bool {
        return ns_found == nullptr && new_attr_ns != nullptr;
    };

    auto is_the_same_namespace_prefix = [&](const deep::xml::namespace_id *declared_ns) -> bool {
        const deep::xml::namespace_id * const ns_to_compare = should_insert_the_new_ns() ? new_attr_ns : ns_found;

        if(declared_ns == nullptr)
            return ns_to_compare == nullptr;

        return ns_to_compare != nullptr && ns_to_compare->get_prefix() == declared_ns->get_prefix();
    };

    for(const deep::xml::attribute &declared_attr : this->attributes_) {
        if(is_the_same_namespace_prefix(declared_attr.get_namespace()) && declared_attr.get_name() == attr.get_name()) {
            rs.assign(deep::xml::tree_result_code::attribute_already_exists_t(), declared_attr);
            return {};
        }
    }

    /* 3. Tenta inserir o namespace do novo atributo caso seja necessário (teoricamente esta parte não vai dar erro) */
    if(should_insert_the_new_ns()) {
        ns_found = this->append_namespace(*new_attr_ns, rs);

        if(rs.has_failed())
            return {};
    }

    /* 4. Insere o novo atributo */
    deep::xml::attribute tmp_attr(attr.get_name(), attr.get_value());

    auto it = this->attributes_.insert(pos, tmp_attr);

    it->set_element_data(*this, ns_found);

    return it;
}

deep::core::basic_double_linked_list<deep::xml::attribute>::iterator deep::xml::detail::element_data::erase_attribute(
        deep::core::basic_double_linked_list<deep::xml::attribute>::const_iterator pos,
        deep::core::result::stack &)
{
    return this->attributes_.erase(pos);
}

std::size_t deep::xml::detail::element_data::get_node_count() const noexcept
{
    return this->child_nodes_.size();
}

deep::core::basic_double_linked_list<deep::xml::node>::iterator deep::xml::detail::element_data::get_node_begin() noexcept
{
    return this->child_nodes_.begin();
}

deep::core::basic_double_linked_list<deep::xml::node>::const_iterator deep::xml::detail::element_data::get_node_begin() const noexcept
{
    return this->child_nodes_.begin();
}

deep::core::basic_double_linked_list<deep::xml::node>::iterator deep::xml::detail::element_data::get_node_end() noexcept
{
    return this->child_nodes_.end();
}

deep::core::basic_double_linked_list<deep::xml::node>::const_iterator deep::xml::detail::element_data::get_node_end() const noexcept
{
    return this->child_nodes_.end();
}

deep::xml::text *deep::xml::detail::element_data::append_node(deep::xml::text &&t)
{
    return this->insert_node(this->get_node_end(), std::move(t))->as_text();
}

deep::xml::text *deep::xml::detail::element_data::append_node(const deep::xml::text &t)
{
    return this->insert_node(this->get_node_end(), t)->as_text();
}

deep::xml::cdata_section *deep::xml::detail::element_data::append_node(deep::xml::cdata_section &&cdata)
{
    return this->insert_node(this->get_node_end(), std::move(cdata))->as_cdata_section();
}

deep::xml::cdata_section *deep::xml::detail::element_data::append_node(const deep::xml::cdata_section &cdata)
{
    return this->insert_node(this->get_node_end(), cdata)->as_cdata_section();
}

deep::xml::element *deep::xml::detail::element_data::append_node(const deep::xml::element &e)
{
    return this->insert_node(this->get_node_end(), e)->as_element();
}

deep::xml::text *deep::xml::detail::element_data::prepend_node(deep::xml::text &&t)
{
    return this->insert_node(this->get_node_begin(), std::move(t))->as_text();
}

deep::xml::text *deep::xml::detail::element_data::prepend_node(const deep::xml::text &t)
{
    return this->insert_node(this->get_node_begin(), t)->as_text();
}

deep::xml::cdata_section *deep::xml::detail::element_data::prepend_node(deep::xml::cdata_section &&cdata)
{
    return this->insert_node(this->get_node_begin(), std::move(cdata))->as_cdata_section();
}

deep::xml::cdata_section *deep::xml::detail::element_data::prepend_node(const deep::xml::cdata_section &cdata)
{
    return this->insert_node(this->get_node_begin(), cdata)->as_cdata_section();
}

deep::xml::element *deep::xml::detail::element_data::prepend_node(const deep::xml::element &e)
{
    return this->insert_node(this->get_node_begin(), e)->as_element();
}

deep::core::basic_double_linked_list<deep::xml::node>::iterator deep::xml::detail::element_data::insert_node(
        deep::core::basic_double_linked_list<deep::xml::node>::const_iterator pos,
        deep::xml::text &&t)
{
    auto it = this->child_nodes_.emplace(pos, std::move(t));

    it->as_text()->set_element_data(*this);

    return it;
}

deep::core::basic_double_linked_list<deep::xml::node>::iterator deep::xml::detail::element_data::insert_node(
        deep::core::basic_double_linked_list<deep::xml::node>::const_iterator pos,
        const deep::xml::text &t)
{
    auto it = this->child_nodes_.emplace(pos, t);

    it->as_text()->set_element_data(*this);

    return it;
}

deep::core::basic_double_linked_list<deep::xml::node>::iterator deep::xml::detail::element_data::insert_node(
        deep::core::basic_double_linked_list<deep::xml::node>::const_iterator pos,
        deep::xml::cdata_section &&cdata)
{
    auto it = this->child_nodes_.emplace(pos, std::move(cdata));

    it->as_cdata_section()->set_element_data(*this);

    return it;
}

deep::core::basic_double_linked_list<deep::xml::node>::iterator deep::xml::detail::element_data::insert_node(
        deep::core::basic_double_linked_list<deep::xml::node>::const_iterator pos,
        const deep::xml::cdata_section &cdata)
{
    auto it = this->child_nodes_.emplace(pos, cdata);

    it->as_cdata_section()->set_element_data(*this);

    return it;
}

deep::core::basic_double_linked_list<deep::xml::node>::iterator deep::xml::detail::element_data::insert_node(
        deep::core::basic_double_linked_list<deep::xml::node>::const_iterator pos,
        const deep::xml::element &e)
{
    auto it = this->child_nodes_.emplace(pos, deep::xml::element(e.get_name()));

    it->as_element()->impl_->parent_element_ = this->element_;
    *it->as_element() = e;

    return it;
}

deep::core::basic_double_linked_list<deep::xml::node>::iterator deep::xml::detail::element_data::erase_node(
        deep::core::basic_double_linked_list<deep::xml::node>::const_iterator pos)
{
    return this->child_nodes_.erase(pos);
}

deep::xml::element *deep::xml::detail::element_data::get_element() noexcept
{
    return this->element_;
}

const deep::xml::element *deep::xml::detail::element_data::get_element() const noexcept
{
    return this->element_;
}

void deep::xml::detail::element_data::assign(const deep::xml::detail::element_data &other)
{
    deep::core::double_linked_list<deep::xml::namespace_id> namespaces_backup;
    deep::core::double_linked_list<deep::xml::node> nodes_backup;
    deep::core::double_linked_list<deep::xml::attribute> attributes_backup;
    deep::xml::namespace_id *associated_ns_backup = nullptr;
    std::string name_backup = other.name_;

    this->name_.swap(name_backup);
    this->child_nodes_.swap(nodes_backup);
    this->attributes_.swap(attributes_backup);
    this->declared_namespaces_.swap(namespaces_backup);
    std::swap(this->associated_namespace_, associated_ns_backup);

    try {
        deep::core::result::stack rs;

        /* 1. Copiar os namespaces */
        auto ensure_namespace_exists = [this](const deep::xml::namespace_id *other_ns, deep::core::result::stack &search_rs) -> deep::xml::namespace_id * {
            if(other_ns == nullptr)
                return this->element_->find_default_namespace();

            deep::xml::namespace_id *ns_found = this->search_best_namespace_match(*other_ns, search_rs);

            if(search_rs.has_succedded())
                return ns_found;

            search_rs.reset();
            return this->append_namespace(*other_ns, search_rs);
        };

        for(const deep::xml::namespace_id &ns : other.declared_namespaces_) {
            if(this->parent_element_ == nullptr) {
                ensure_namespace_exists(&ns, rs);
            } else {
                this->append_namespace(ns, rs);
            }

            if(rs.has_failed())
                deep::core::show_message_and_exit(1, "Erro ao copiar um declared_namespace para outro element: %s", rs.get_message());
        }

        this->associated_namespace_ = ensure_namespace_exists(other.associated_namespace_, rs);

        if(rs.has_failed())
            deep::core::show_message_and_exit(1, "Erro ao copiar o namespace associado para outro element: %s", rs.get_message());

        /* 2. Copiar os atributos */
        for(const deep::xml::attribute &attr : other.attributes_) {
            this->append_attribute(attr, rs);

            if(rs.has_failed())
                deep::core::show_message_and_exit(1, "Erro ao copiar um atributo para outro element: %s", rs.get_message());
        }

        /* 3. Copiar os nós filhos */
        for(const deep::xml::node &n : other.child_nodes_) {
            switch(n.get_type()) {
            case deep::xml::node_type::cdata_section:
                this->append_node(*n.as_cdata_section());
                break;

            case deep::xml::node_type::text:
                this->append_node(*n.as_text());
                break;

            case deep::xml::node_type::element:
                this->append_node(*n.as_element());
                break;
            }
        }
    } catch(...) {
        this->child_nodes_.swap(nodes_backup);
        this->attributes_.swap(attributes_backup);
        this->declared_namespaces_.swap(namespaces_backup);
        this->name_.swap(name_backup);
        std::swap(this->associated_namespace_, associated_ns_backup);

        throw;
    }
}

deep::xml::namespace_id *deep::xml::detail::element_data::search_best_namespace_match(const deep::xml::namespace_id &ns, deep::core::result::stack &rs)
{
    return this->search_best_namespace_match(ns, {}, rs);
}

deep::xml::namespace_id *deep::xml::detail::element_data::search_best_namespace_match(const deep::xml::namespace_id &ns,
                                                                                      deep::core::basic_double_linked_list<deep::xml::namespace_id>::const_iterator ignored_it,
                                                                                      deep::core::result::stack &rs)
{
    deep::xml::namespace_id *best_ns_match = nullptr;
    std::unordered_set<std::string> visible_prefix_list;

    deep::xml::detail::element_data * current_data = this;

    while(current_data != nullptr && (best_ns_match == nullptr || *best_ns_match != ns)) {
        for(auto it = current_data->declared_namespaces_.begin(); it != current_data->declared_namespaces_.end(); ++it) {
            if(ignored_it == it)
                continue;

            deep::xml::namespace_id &declared_ns = *it;

            if(visible_prefix_list.find(declared_ns.get_prefix()) != visible_prefix_list.end())
                continue;

            visible_prefix_list.insert(declared_ns.get_prefix());

            if(best_ns_match == nullptr) {
                if(declared_ns.get_prefix() == ns.get_prefix() || declared_ns.get_uri() == ns.get_uri())
                    best_ns_match = &declared_ns;
            } else {
                if(best_ns_match->get_uri() != ns.get_uri()) {
                    if(declared_ns.get_uri() == ns.get_uri())
                        best_ns_match = &declared_ns;
                } else {
                    if(best_ns_match->get_prefix() != ns.get_prefix() && declared_ns == ns)
                        best_ns_match = &declared_ns;
                }
            }
        }

        if(current_data->parent_element_ != nullptr)
            current_data = &*current_data->parent_element_->impl_;
        else
            current_data = nullptr;
    }

    if(best_ns_match == nullptr) {
        rs.assign(deep::xml::tree_result_code::namespace_not_found_t(), ns);
    } else if(best_ns_match->get_uri() != ns.get_uri()) {
        rs.assign(deep::xml::tree_result_code::namespace_mismatch_t(), *best_ns_match, ns);
        best_ns_match = nullptr;
    }

    return best_ns_match;
}

void deep::xml::detail::element_data::update_attribute_info(deep::xml::detail::attribute_data &attr_data,
                                                            const std::string &name,
                                                            const deep::xml::namespace_id *ns,
                                                            deep::core::result::stack &rs)
{
    /* 1. Verifica se alguma alteração precisa ser feita */
    const bool name_differs = attr_data.name_ != name;
    const bool ns_differs = ns != nullptr && (attr_data.namespace_ == nullptr || *attr_data.namespace_ != *ns);

    if(!name_differs && !ns_differs)
        return;

    /* 2. Verifica se o novo namespace existe e pode ser utilizado */
    deep::xml::namespace_id *new_ns = nullptr;

    if(ns != nullptr) {
        new_ns = this->search_best_namespace_match(*ns, rs);

        if(rs.has_failed())
            return;
    }

    /* 3. Verifica se já existe um atributo com o mesmo nome+namespace declarado no elemento */
    for(const deep::xml::attribute &attr : this->attributes_) {
        if(new_ns != nullptr && attr.get_namespace() != nullptr && new_ns->get_prefix() != attr.get_namespace()->get_prefix())
            continue;

        if(!name_differs && attr.get_name() == attr_data.name_)
            continue;

        if(attr.get_name() == name) {
            rs.assign(deep::xml::tree_result_code::attribute_already_exists_t(), attr);
            return;
        }
    }

    /* 4. Atualiza o namespace e o nome */
    attr_data.name_ = name;
    attr_data.namespace_ = new_ns;
}

bool deep::xml::detail::element_data::namespace_pointer_is_being_used(const deep::xml::namespace_id *ns_ptr) const
{
    if(this->associated_namespace_ == ns_ptr)
        return true;

    for(const deep::xml::attribute &attr : this->attributes_) {
        if(attr.get_namespace() == ns_ptr)
            return true;
    }

    for(const deep::xml::node &n : this->child_nodes_) {
        if(n.get_type() == deep::xml::node_type::element && n.as_element()->impl_->namespace_pointer_is_being_used(ns_ptr))
            return true;
    }

    return false;
}

void deep::xml::detail::element_data::collect_all_items_using_the_namespace_pointer(const deep::xml::namespace_id *ns_ptr,
                                                                                    std::vector<deep::xml::attribute *> &attributes,
                                                                                    std::vector<deep::xml::element *> &elements)
{
    if(this->associated_namespace_ == ns_ptr)
        elements.push_back(this->element_);

    for(deep::xml::attribute &attr : this->attributes_) {
        if(attr.get_namespace() == ns_ptr)
            attributes.push_back(&attr);
    }

    for(deep::xml::node &n : this->child_nodes_) {
        if(n.get_type() == deep::xml::node_type::element)
            n.as_element()->impl_->collect_all_items_using_the_namespace_pointer(ns_ptr, attributes, elements);
    }
}
