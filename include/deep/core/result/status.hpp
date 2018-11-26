#ifndef DEEP_CORE_RESULT_STATUS_HPP_INCLUDED
#define DEEP_CORE_RESULT_STATUS_HPP_INCLUDED

#include "deep/core/result/status_item.hpp"

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace result {
namespace detail {

struct status_data;

} /* detail */

class DEEPBASE_CORE_VISIBILITY_CLASS status
{
public:
    using status_item_list = deep::core::result::range<deep::core::result::status_item>;

    status() noexcept;
    status(status &&other);
    status(const status &other);
    status(const status_item &item);
    status &operator=(status &&other);
    status &operator=(const status &other);
    status &operator=(const status_item &item);
    ~status();

    void reset() noexcept;
    void swap(status &other) noexcept;

    int get_value() const noexcept;
    bool is_empty() const noexcept;
    bool has_failed() const noexcept;
    bool has_succedded() const noexcept;
    severity get_severity() const noexcept;
    const char * get_message() const noexcept;

    status_item get_top() const;
    void append(status_item &&item);
    void append(const status_item &item);

    status_item_list get_items() const;
    status_item_list &get_item_range() noexcept;
    const status_item_list &get_item_range() const;

    bool operator==(const status &other) const noexcept;
    bool operator!=(const status &other) const noexcept;

private:
    //template <typename T, int V> friend bool operator==(const status &, status_code<T, V>) noexcept;
    //template <typename T, int V> friend bool operator!=(const status &, status_code<T, V>) noexcept;
    //*template <typename T, int V> friend bool operator==(status_code<T, V>, const status &) noexcept;
    //*template <typename T, int V> friend bool operator!=(status_code<T, V>, const status &) noexcept;

    deep::core::result::detail::status_data * impl_;
};

template <typename T, int V> bool operator==(const deep::core::result::status &status, status_code<T, V> code) noexcept
{
    auto item = status.get_top();
    return item == code;
}

template <typename T, int V> bool operator!=(const deep::core::result::status &status, status_code<T, V> code) noexcept
{
    auto item = status.get_top();
    return item != code;
}

template <typename T, int V> bool operator==(status_code<T, V> code, const deep::core::result::status &status) noexcept
{
    auto item = status.get_top();
    return item == code;
}

template <typename T, int V> bool operator!=(status_code<T, V> code, const deep::core::result::status &status) noexcept
{
    auto item = status.get_top();
    return item != code;
}

} /* resul */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULT_STATUS_HPP_INCLUDED */
