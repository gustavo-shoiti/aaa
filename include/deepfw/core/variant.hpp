#ifndef __DEEPFW_CORE_VARIANT_HPP_INCLUDED
#define __DEEPFW_CORE_VARIANT_HPP_INCLUDED

#include "deepfw/core/minmax.hpp"

#include <type_traits>
#include <utility>

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {
namespace detail {

struct last_item_tag {};

template <typename Head, typename Tail = deepfw::core::detail::last_item_tag> struct type_list;

template <typename Head> struct type_list<Head, deepfw::core::detail::last_item_tag> {
    typedef Head type;

    struct append {
        template <typename T> struct type : deepfw::core::detail::type_list<Head, deepfw::core::detail::type_list<T>> {
            typedef deepfw::core::detail::type_list<Head, deepfw::core::detail::type_list<T>> result;
        };
    };
};

template <typename Head, typename Next, typename Tail> struct type_list<Head, deepfw::core::detail::type_list<Next, Tail>> {
    typedef Head type;
    typedef deepfw::core::detail::type_list<Next, Tail> next;

    struct append {
        template <typename T> struct type : deepfw::core::detail::type_list<Head, typename next::append::template type<T>::result> {
            typedef deepfw::core::detail::type_list<Head, typename next::append::template type<T>::result> result;
        };
    };
};

namespace type_list_utilities {

static const unsigned int index_not_found = 0xFFFFFFFF;

template <typename T> struct get_last;

template <typename Head> struct get_last<deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag>> {
    typedef Head type;
};

template <typename Head, typename Tail> struct get_last<deepfw::core::detail::type_list<Head, Tail>> {
    typedef typename deepfw::core::detail::type_list_utilities::get_last<Tail>::type type;
};

template <typename T> struct get_size;

template <typename Head> struct get_size<deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag>> {
    static const unsigned int value = 1;
};

template <typename Head, typename Tail> struct get_size<deepfw::core::detail::type_list<Head, Tail>> {
    static const unsigned int value = 1 + deepfw::core::detail::type_list_utilities::get_size<Tail>::value;
};

template <typename List, typename T, unsigned int N = 0> struct get_index_impl;

template <typename T, unsigned int N> struct get_index_impl<deepfw::core::detail::last_item_tag, T, N> {
    static const unsigned int value = deepfw::core::detail::type_list_utilities::index_not_found;
};

template <typename Head, typename Tail, typename T, unsigned int N> struct get_index_impl<deepfw::core::detail::type_list<Head, Tail>, T, N> {
    static const unsigned int value = deepfw::core::detail::type_list_utilities::get_index_impl<Tail, T, N + 1>::value;
};

template <typename T, typename Tail, unsigned int N> struct get_index_impl<deepfw::core::detail::type_list<T, Tail>, T, N> {
    static const unsigned int value = N;
};

template <typename List, typename T> struct get_index {
    static const unsigned int value = deepfw::core::detail::type_list_utilities::get_index_impl<List, T>::value;
};

template <typename List, typename T> struct has_type {
    static const bool value = deepfw::core::detail::type_list_utilities::get_index<List, T>::value != deepfw::core::detail::type_list_utilities::index_not_found;
};

template <typename List> struct get_greater_type_size;

template <typename Head> struct get_greater_type_size<deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag>> {
    static const unsigned int value = sizeof(Head);
};

template <typename Head, typename Tail> struct get_greater_type_size<deepfw::core::detail::type_list<Head, Tail>> {
    static const unsigned int value = deepfw::core::max<
                                          unsigned int,
                                          sizeof(Head),
                                          deepfw::core::detail::type_list_utilities::get_greater_type_size<Tail>::value
                                      >::value;
};

template <typename List> struct get_strictest_alignment;

template <typename Head> struct get_strictest_alignment<deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag>> {
    static const unsigned int value = alignof(Head);
};

template <typename Head, typename Tail> struct get_strictest_alignment<deepfw::core::detail::type_list<Head, Tail>> {
    static const unsigned int value = deepfw::core::max<
                                          unsigned int,
                                          alignof(Head),
                                          deepfw::core::detail::type_list_utilities::get_strictest_alignment<Tail>::value
                                      >::value;
};

template <typename T, unsigned int N, unsigned int C = 0> struct remove_at_impl;

template <typename Head, typename Tail, unsigned int N> struct remove_at_impl<deepfw::core::detail::type_list<Head, Tail>, N, N> {
    typedef Tail result;
};

template <typename Head, typename Tail, unsigned int N, unsigned int C> struct remove_at_impl<deepfw::core::detail::type_list<Head, Tail>, N, C> {
    typedef deepfw::core::detail::type_list<Head, typename deepfw::core::detail::type_list_utilities::remove_at_impl<typename deepfw::core::detail::type_list<Head, Tail>::next, N, C + 1>::result> result;
};

template <typename T, unsigned int N> struct remove_at {
    typedef typename deepfw::core::detail::type_list_utilities::remove_at_impl<T, N>::result result;
};

template <typename List, typename T> struct remove_matching_last_type;

template <typename T> struct remove_matching_last_type<deepfw::core::detail::type_list<T, deepfw::core::detail::last_item_tag>, T> {
    typedef deepfw::core::detail::last_item_tag type;
};

template <typename Head, typename T> struct remove_matching_last_type<deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag>, T> {
    typedef deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag> type;
};

template <typename Head, typename Tail, typename T> struct remove_matching_last_type<deepfw::core::detail::type_list<Head, Tail>, T> {
    typedef deepfw::core::detail::type_list<Head, Tail> type;
};

template <typename List, typename T> struct remove_type_sequence_at_end_impl;

template <typename Head, typename T> struct remove_type_sequence_at_end_impl<deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag>, T> {
    typedef typename deepfw::core::detail::type_list_utilities::remove_matching_last_type<
                deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag>,
                T
            >::type type;
};

template <typename Head, typename Tail, typename T> struct remove_type_sequence_at_end_impl<deepfw::core::detail::type_list<Head, Tail>, T> {
    typedef typename deepfw::core::detail::type_list_utilities::remove_matching_last_type<
                deepfw::core::detail::type_list<
                    Head,
                    typename deepfw::core::detail::type_list_utilities::remove_type_sequence_at_end_impl<Tail, T>::type
                >,
                T
            >::type type;
};

template <typename List, typename T> struct remove_type_sequence_at_end {
    typedef typename deepfw::core::detail::type_list_utilities::remove_type_sequence_at_end_impl<List, T>::type result;
};

} /* type_list_utilities */
} /* detail */
} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

namespace deepfw {
DEEPFW_VERSIONNAMESPACE_BEGIN
namespace core {

template <typename T0, typename T1 = void, typename T2 = void, typename T3 = void, typename T4 = void,
                       typename T5 = void, typename T6 = void, typename T7 = void, typename T8 = void,
                       typename T9 = void, typename T10 = void, typename T11 = void, typename T12 = void,
                       typename T13 = void, typename T14 = void, typename T15 = void, typename T16 = void>
class variant
{
    typedef typename deepfw::core::detail::type_list_utilities::remove_type_sequence_at_end<
                typename deepfw::core::detail::type_list<T0>::append::template type<T1>
                                                            ::append::template type<T2>
                                                            ::append::template type<T3>
                                                            ::append::template type<T4>
                                                            ::append::template type<T5>
                                                            ::append::template type<T6>
                                                            ::append::template type<T7>
                                                            ::append::template type<T8>
                                                            ::append::template type<T9>
                                                            ::append::template type<T10>
                                                            ::append::template type<T11>
                                                            ::append::template type<T12>
                                                            ::append::template type<T13>
                                                            ::append::template type<T14>
                                                            ::append::template type<T15>
                                                            ::append::template type<T16>::result,
                void
            >::result v_type_list;

    template <typename T, typename Func, unsigned int N = 0> struct v_visit_type_list;

    template <typename Head, typename Func, unsigned int N> struct v_visit_type_list<deepfw::core::detail::type_list<Head, deepfw::core::detail::last_item_tag>, Func, N> {
        static void run(Func &&f, const void *storage, unsigned int current_index) {
            if(current_index == N)
                std::forward<Func>(f)(*reinterpret_cast<const Head *>(storage));
        }
    };

    template <typename Head, typename Tail, typename Func, unsigned int N> struct v_visit_type_list<deepfw::core::detail::type_list<Head, Tail>, Func, N> {
        static void run(Func f, const void *storage, unsigned int current_index) {
            if(current_index == N)
                std::forward<Func>(f)(*reinterpret_cast<const Head *>(storage));
            else
                variant::v_visit_type_list<Tail, Func, N + 1>::run(std::forward<Func>(f), storage, current_index);
        }
    };

public:
    template <typename U>
    inline variant(U u, typename std::enable_if<
                            deepfw::core::detail::type_list_utilities::has_type<
                                v_type_list,
                                U
                            >::value
                        >::type * = nullptr)
    {
        this->index_ = deepfw::core::detail::type_list_utilities::get_index<v_type_list, U>::value;
        this->func_table_ = this->generate_function_table<U>();
        this->func_table_.copy_construct_(&this->storage_, &u);
    }

    inline variant(const variant &other) {
        this->index_ = other.index_;
        this->func_table_ = other.func_table_;

        this->func_table_.copy_construct_(&this->storage_, &other.storage_);
    }

    inline variant() {
        this->index_ = deepfw::core::detail::type_list_utilities::get_index<v_type_list, T0>::value;
        this->func_table_ = this->generate_function_table<T0>();
        this->func_table_.default_construct_(&this->storage_);
    }

    inline ~variant() {
        if(this->func_table_.destruct_ != nullptr)
            this->func_table_.destruct_(&this->storage_);
    }

    unsigned int get_index() const {
        return this->index_;
    }

    template <typename F>
    inline void visit(F &&func) const {
        variant::v_visit_type_list<v_type_list, F>::run(std::forward<F>(func), &this->storage_, this->index_);
    }

//    template <typename F>
//    inline void visit(F func) const {
//
//    }

    inline variant &operator=(const variant &other) {
        if(this->func_table_.destruct_ != nullptr)
            this->func_table_.destruct_(&this->storage_);

        this->index_ = other.index_;
        this->func_table_ = other.func_table_;

        this->func_table_.copy_construct_(&this->storage_, &other.storage_);
        return *this;
    }

private:
    struct v_func_table {
        void (*destruct_)(void *);
        void (*default_construct_)(void *);
        void (*copy_construct_)(void *, const void *);
    };

    template <typename U> inline typename std::enable_if<std::is_default_constructible<U>::value, v_func_table>::type generate_function_table() {
        v_func_table ft;

        ft.destruct_ = &variant::destruct_obj_impl<U>;
        ft.default_construct_ = &variant::default_construct_obj_impl<U>;
        ft.copy_construct_ = &variant::copy_construct_obj_impl<U>;

        return ft;
    }

    template <typename U> inline typename std::enable_if<!std::is_default_constructible<U>::value, v_func_table>::type generate_function_table() {
        v_func_table ft;

        ft.destruct_ = &variant::destruct_obj_impl<U>;
        ft.default_construct_ = nullptr;
        ft.copy_construct_ = &variant::copy_construct_obj_impl<U>;

        return ft;
    }

    template <typename U>
    inline static void destruct_obj_impl(void *obj) {
        reinterpret_cast<U *>(obj)->~U();
    }

    template <typename U>
    inline static void default_construct_obj_impl(void *obj) {
        new (obj) U();
    }

    template <typename U>
    inline static void copy_construct_obj_impl(void *target, const void *source) {
        new (target) U(*reinterpret_cast<const U *>(source));
    }

    unsigned int index_;
    v_func_table func_table_;

    typename std::aligned_storage<
        deepfw::core::detail::type_list_utilities::get_greater_type_size<v_type_list>::value,
        deepfw::core::detail::type_list_utilities::get_strictest_alignment<v_type_list>::value
    >::type storage_;
};

} /* core */
DEEPFW_VERSIONNAMESPACE_END
} /* deepfw */

#endif /* __DEEPFW_CORE_VARIANT_HPP_INCLUDED */
