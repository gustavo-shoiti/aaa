#ifndef DEEP_CORE_ERROR_HPP_INCLUDED
#define DEEP_CORE_ERROR_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/tag_invoke.hpp"

#include <string>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_CORE_VISIBILITY_HIDDEN base_error_data
{
protected:
    constexpr base_error_data() noexcept = default;
    constexpr base_error_data(base_error_data &&) noexcept = default;
    constexpr base_error_data(const base_error_data &) noexcept = default;
    ~base_error_data() noexcept = default;

    constexpr base_error_data &operator=(base_error_data &&) noexcept = default;
    constexpr base_error_data &operator=(const base_error_data &) noexcept = default;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN error_data_handler
{
    void (*copy_construct_)(deep::core::base_error_data *&target, const deep::core::base_error_data *source);
    void (*destruct_)(deep::core::base_error_data *&data);
    std::string (*get_message_)(const deep::core::base_error_data *data);
};

namespace detail {

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE is_specific_error_fn
{
    template <typename DelayEvaluation = T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto operator()(const deep::core::error_data_handler *h, const deep::core::base_error_data *data) const noexcept(deep::core::is_nothrow_tag_invocable<
                                                                                                                                                                           deep::core::detail::is_specific_error_fn<DelayEvaluation>,
                                                                                                                                                                           const deep::core::error_data_handler *,
                                                                                                                                                                           const deep::core::base_error_data *
                                                                                                                                                                       >::value)
        -> deep::core::tag_invoke_result_t<
              deep::core::detail::is_specific_error_fn<DelayEvaluation>,
              const deep::core::error_data_handler *,
              const deep::core::base_error_data *
           >
    {
        return deep::core::tag_invoke(*this, h, data);
    }
};

struct DEEPBASE_CORE_VISIBILITY_CLASS from_specific_error_fn
{
    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::is_tag_invocable<
                                                              from_specific_error_fn,
                                                              const deep::core::error_data_handler *&,
                                                              deep::core::base_error_data *&,
                                                              T &&
                                                          >::value
                                                      > operator()(const deep::core::error_data_handler *&handler, deep::core::base_error_data *&data, T &&se) const noexcept(deep::core::is_nothrow_tag_invocable<
                                                                                                                                                                                  from_specific_error_fn,
                                                                                                                                                                                  const deep::core::error_data_handler *&,
                                                                                                                                                                                  deep::core::base_error_data *&,
                                                                                                                                                                                  T &&
                                                                                                                                                                              >::value)
    {
        deep::core::tag_invoke(*this, handler, data, std::forward<T>(se));
    }
};

template <typename T>
struct DEEPBASE_CORE_VISIBILITY_CLASSTEMPLATE to_specific_error_fn
{
    template <typename DelayEvaluation = T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr auto operator()(const deep::core::error_data_handler *handler, const deep::core::base_error_data *data) const noexcept(deep::core::is_nothrow_tag_invocable<
                                                                                                                                                                                 deep::core::detail::to_specific_error_fn<DelayEvaluation>,
                                                                                                                                                                                 const deep::core::error_data_handler *,
                                                                                                                                                                                 const deep::core::base_error_data *
                                                                                                                                                                             >::value)
        -> deep::core::tag_invoke_result_t<
               deep::core::detail::to_specific_error_fn<DelayEvaluation>,
               const deep::core::error_data_handler *,
               const deep::core::base_error_data *
           >
    {
        return deep::core::tag_invoke(*this, handler, data);
    }
};

} /* detail */

constexpr deep::core::detail::from_specific_error_fn from_specific_error{};

template <typename T>
constexpr deep::core::detail::is_specific_error_fn<T> is_specific_error{};

template <typename T>
constexpr deep::core::detail::to_specific_error_fn<T> to_specific_error{};

class DEEPBASE_CORE_VISIBILITY_CLASS error
{
public:
    error() noexcept;
    error(error &&other) noexcept;
    error(const error &other);
    ~error();

    void swap(error &other) noexcept;

    std::string get_message() const;

    error &operator=(error &&other) noexcept;
    error &operator=(const error &other);

    /* TODO: comparsion operators? */

    template <
        typename T,
        std::enable_if_t<
            deep::core::is_invocable<
                DEEP_CORE_TAG_T(deep::core::from_specific_error),
                const deep::core::error_data_handler *&,
                deep::core::base_error_data *&,
                T &&
            >::value,
            int
        > = 0
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE error(T &&se) noexcept(deep::core::is_nothrow_invocable<
                                                                         DEEP_CORE_TAG_T(deep::core::from_specific_error),
                                                                         const deep::core::error_data_handler *&,
                                                                         deep::core::base_error_data *&,
                                                                         T &&
                                                                     >::value)
        : error()
    {
        deep::core::from_specific_error(this->handler_, this->data_, std::forward<T>(se));
    }

    template <typename T>
    std::enable_if_t<
        !std::is_same<deep::core::remove_cvref_t<T>, deep::core::error>::value && std::is_constructible<deep::core::error, T &&>::value,
        deep::core::error &
    > DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE operator=(T &&se) noexcept(std::is_nothrow_constructible<deep::core::error, T &&>::value)
    {
        deep::core::error(std::forward<T>(se)).swap(*this);
        return *this;
    }

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::is_invocable_r<
                                                              bool,
                                                              DEEP_CORE_TAG_T(deep::core::is_specific_error<T>),
                                                              const deep::core::error_data_handler *,
                                                              const deep::core::base_error_data *
                                                          >::value,
                                                          bool
                                                      > is() const noexcept(deep::core::is_nothrow_invocable_r<
                                                                                bool,
                                                                                DEEP_CORE_TAG_T(deep::core::is_specific_error<T>),
                                                                                const deep::core::error_data_handler *,
                                                                                const deep::core::base_error_data *
                                                                            >::value)
    {
        if(this->handler_ == nullptr)
            return false;

        return deep::core::is_specific_error<T>(this->handler_, this->data_);
    }

    template <typename T>
    DEEPBASE_CORE_VISIBILITY_METHODTEMPLATE constexpr std::enable_if_t<
                                                          deep::core::is_invocable_r<
                                                              T,
                                                              DEEP_CORE_TAG_T(deep::core::to_specific_error<T>),
                                                              const deep::core::error_data_handler *,
                                                              const deep::core::base_error_data *
                                                          >::value,
                                                          T
                                                      > to() const noexcept(deep::core::is_nothrow_invocable_r<
                                                                                T,
                                                                                DEEP_CORE_TAG_T(deep::core::to_specific_error<T>),
                                                                                const deep::core::error_data_handler *,
                                                                                const deep::core::base_error_data *
                                                                            >::value)
    {
        if(this->handler_ == nullptr)
            return {};

        return deep::core::to_specific_error<T>(this->handler_, this->data_);
    }

private:
    deep::core::base_error_data *data_;
    const deep::core::error_data_handler *handler_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_ERROR_HPP_INCLUDED */
