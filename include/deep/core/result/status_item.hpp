#ifndef DEEP_CORE_RESULT_STATUSITEM_HPP_INCLUDED
#define DEEP_CORE_RESULT_STATUSITEM_HPP_INCLUDED

#include "deep/core/result/status_code.hpp"
#include "deep/core/result/category.hpp"
#include "deep/core/result/range.hpp"
#include "deep/core/result/argument.hpp"

#include <string>
#include <unordered_map>
#include <type_traits>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {
namespace result {

struct status_item_data;

} /* result */
} /* detail */

namespace result {

extern template class range<deep::core::result::argument>;

class DEEPBASE_CORE_VISIBILITY_CLASS status_item
{
public:
    using argument_list = deep::core::result::range<deep::core::result::argument>;

    status_item() noexcept;
    status_item(status_item &&other) noexcept;
    status_item(const status_item &other) noexcept;
    status_item &operator=(status_item &&other) noexcept;
    status_item &operator=(const status_item &other) noexcept;
    ~status_item();

    template <typename Category, int Value>
    explicit status_item(status_code<Category, Value> code) noexcept
        : impl_(construct(code.get_value(), Category::instance()))
    {
    }

    void reset() noexcept;
    void swap(status_item &other) noexcept;

    bool has_succedded() const noexcept;
    bool has_failed() const noexcept;
    int get_value() const noexcept;

    const category &get_category() const noexcept;
    const char * get_message() const noexcept;

    void set_severity(severity severity) noexcept;
    severity get_severity() const noexcept;

    void set_argument(const char * name, const char * value) noexcept;
    void set_argument(const std::string &name, const std::string &value);
    void set_arguments(const std::unordered_map<std::string, std::string> &arguments);
    argument_list get_arguments() noexcept;
    argument_list &get_argument_range() noexcept;
    const argument_list &get_argument_range() const noexcept;
    const char * get_argument_value(const std::string &name);

    bool operator==(const status_item &other) const noexcept;
    bool operator!=(const status_item &other) const noexcept;

private:
    template <typename T, int V> friend bool operator==(const status_item &, status_code<T, V>) noexcept;
    template <typename T, int V> friend bool operator!=(const status_item &, status_code<T, V>) noexcept;

    deep::core::detail::result::status_item_data * impl_;
    static deep::core::detail::result::status_item_data * construct(int value, const category &category);
};

template <typename T, int V> bool operator==(const deep::core::result::status_item &item, deep::core::result::status_code<T, V> code) noexcept
{
    deep::core::result::status_item other(code);
    return item == other;
}

template <typename T, int V> bool operator!=(const deep::core::result::status_item &item, deep::core::result::status_code<T, V> code) noexcept
{
    deep::core::result::status_item other(code);
    return item != other;
}

} /* result */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_RESULT_STATUSITEM_HPP_INCLUDED */
