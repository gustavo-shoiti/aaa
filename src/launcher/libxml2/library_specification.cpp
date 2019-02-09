#include "deep/launcher/libxml2/library_specification.hpp"
#include "deep/launcher/libxml2/detail/functions_impl.hpp"

#include "deep/launcher/abstract_library_dependency.hpp"


class DEEPBASE_LAUNCHERLIBXML2_VISIBILITY_HIDDEN deep::launcher::libxml2::library_specification::data final : public deep::launcher::abstract_library_dependency
{
public:
    ~data();

    void global_initialize(deep::core::result::stack &) override;
    void global_finalize() noexcept override;
    void thread_initialize(deep::core::result::stack &) override;
    void thread_finalize() noexcept override;

    deep::launcher::libxml2::functions functions_;
};

deep::launcher::libxml2::library_specification::~library_specification() = default;

deep::launcher::libxml2::library_specification &deep::launcher::libxml2::library_specification::create_static_instance()
{
    static deep::launcher::libxml2::library_specification spec;
    return spec;
}

const deep::launcher::libxml2::functions *deep::launcher::libxml2::library_specification::get_functions() const noexcept
{
    return &this->impl_->functions_;
}

deep::launcher::libxml2::library_specification::library_specification() = default;

/*** internal ***/
deep::launcher::libxml2::library_specification::data::~data()
{
}

void deep::launcher::libxml2::library_specification::data::global_initialize(deep::core::result::stack &)
{
#define DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(_m_Name) \
    deep::launcher::libxml2::detail::functions_data::emplace(this->functions_, #_m_Name, reinterpret_cast<void *>(&::_m_Name))

    /*
    * Por favor, mantenha a lista de funções em ordem alfabetica
    */
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlAddChild);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlCopyDoc);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlCopyNode);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlDocDumpMemoryEnc);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlDocGetRootElement);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlFreeDoc);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlFreeNode);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlHasNsProp);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlNewCDataBlock);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlNewDoc);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlNewNode);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlNewTextLen);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlNodeGetContent);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlReadFile);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlReadMemory);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlSaveFileEnc);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlSetNsProp);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlStrlen);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlUnlinkNode);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlUnsetProp);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlXPathNodeSetContains);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlOutputBufferCreateIO);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlXPathNodeSetCreate);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlOutputBufferClose);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlXPathFreeNodeSet);
    DEEPLAUNCHER_LIBXML2_ADD_FUNCTION(xmlC14NExecute);

#undef DEEPLAUNCHER_LIBXML2_ADD_FUNCTION

    deep::launcher::libxml2::detail::functions_data::set_free_func(this->functions_, &xmlFree);
    deep::launcher::libxml2::detail::functions_data::set_init_generic_error_default_func(this->functions_, &::initGenericErrorDefaultFunc);

    ::xmlInitParser();
}

void deep::launcher::libxml2::library_specification::data::global_finalize() noexcept
{
    ::xmlCleanupParser();

    deep::launcher::libxml2::detail::functions_data::clear(this->functions_);
}

void deep::launcher::libxml2::library_specification::data::thread_initialize(deep::core::result::stack &)
{
}

void deep::launcher::libxml2::library_specification::data::thread_finalize() noexcept
{
}
