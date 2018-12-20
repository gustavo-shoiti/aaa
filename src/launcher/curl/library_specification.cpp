#include "deep/launcher/curl/library_specification.hpp"
#include "deep/launcher/curl/detail/functions_impl.hpp"

#include "deep/launcher/abstract_library_dependency.hpp"

class DEEPBASE_LAUNCHERCURL_VISIBILITY_HIDDEN deep::launcher::curl::library_specification::data final : public deep::launcher::abstract_library_dependency
{
public:
    ~data();

    void global_initialize(deep::core::result::status &) override;
    void global_finalize() noexcept override;
    void thread_initialize(deep::core::result::status &) override;
    void thread_finalize() noexcept override;

    deep::launcher::curl::functions functions_;
};

deep::launcher::curl::library_specification::~library_specification() = default;

deep::launcher::curl::library_specification &deep::launcher::curl::library_specification::create_static_instance()
{
    static deep::launcher::curl::library_specification spec;
    return spec;
}

const deep::launcher::curl::functions *deep::launcher::curl::library_specification::get_functions() const noexcept
{
    return &this->impl_->functions_;
}

deep::launcher::curl::library_specification::library_specification() = default;

/*** internal ***/
deep::launcher::curl::library_specification::data::~data()
{
}

void deep::launcher::curl::library_specification::data::global_initialize(deep::core::result::status &)
{
#define DEEPLAUNCHER_CURL_ADD_FUNCTION(_m_Name) \
    deep::launcher::curl::detail::functions_data::emplace(this->functions_, #_m_Name, reinterpret_cast<void *>(&::_m_Name))

    /*
    * Por favor, mantenha a lista de funções em ordem alfabetica
    */
    DEEPLAUNCHER_CURL_ADD_FUNCTION(curl_easy_cleanup);
    DEEPLAUNCHER_CURL_ADD_FUNCTION(curl_easy_getinfo);
    DEEPLAUNCHER_CURL_ADD_FUNCTION(curl_easy_init);
    DEEPLAUNCHER_CURL_ADD_FUNCTION(curl_easy_perform);
    DEEPLAUNCHER_CURL_ADD_FUNCTION(curl_easy_setopt);
    DEEPLAUNCHER_CURL_ADD_FUNCTION(curl_easy_strerror);
    DEEPLAUNCHER_CURL_ADD_FUNCTION(curl_slist_append);
    DEEPLAUNCHER_CURL_ADD_FUNCTION(curl_slist_free_all);

#undef DEEPLAUNCHER_CURL_ADD_FUNCTION

    ::curl_global_init(CURL_GLOBAL_WIN32);
}

void deep::launcher::curl::library_specification::data::global_finalize() noexcept
{
    ::curl_global_cleanup();

   deep::launcher::curl::detail::functions_data::clear(this->functions_);
}

void deep::launcher::curl::library_specification::data::thread_initialize(deep::core::result::status &)
{
}

void deep::launcher::curl::library_specification::data::thread_finalize() noexcept
{
}
