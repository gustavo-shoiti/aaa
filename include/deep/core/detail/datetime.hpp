#ifndef DEEP_CORE_DETAIL_DATETIME_HPP_INCLUDED
#define DEEP_CORE_DETAIL_DATETIME_HPP_INCLUDED

#include "deep/core/config.h"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/math.hpp"

#include <cstdint>

namespace deep {
namespace core {
DEEPBASE_VERSIONNAMESPACE_BEGIN
namespace detail {

static inline constexpr std::int32_t jd_for_epoch() noexcept { return 2440588; }
static inline constexpr std::int32_t msecs_per_day() noexcept { return 24*60*60*1000; }

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE
std::enable_if_t<
    std::is_integral<T>::value && std::is_unsigned<T>::value,
    T
> inline floordiv(T a, unsigned int b)
{
    return a / b;
}

template <typename T>
DEEPBASE_CORE_VISIBILITY_FUNCTIONTEMPLATE
std::enable_if_t<
    std::is_integral<T>::value && !std::is_unsigned<T>::value,
    T
> inline floordiv(T a, int b)
{
    return (a - (a < 0 ? b - 1 : 0)) / b;
}

class DEEPBASE_CORE_VISIBILITY_HIDDEN julian_day_number
{
public:
    constexpr julian_day_number() noexcept = default;

    unsigned int get_day() const noexcept { return this->get_internal().day_; }
    unsigned int get_month() const noexcept { return this->get_internal().month_; }
    int get_year() const noexcept { return this->get_internal().year_; }
    void get_dmy(unsigned int *day, unsigned int *month, int *year) const noexcept {
        internal_date id = this->get_internal();
        if(day != nullptr) *day = id.day_;
        if(month != nullptr) *month = id.month_;
        if(year != nullptr) *year = id.year_;
    }

    void set_day(unsigned int day) noexcept { internal_date id = this->get_internal(); id.day_ = day; this->set_value_from_internal(id); }
    void set_month(unsigned int month) noexcept { internal_date id = this->get_internal(); id.month_ = month; this->set_value_from_internal(id); }
    void set_year(int year) noexcept { internal_date id = this->get_internal(); id.year_ = year; this->set_value_from_internal(id); }
    void set_dmy(unsigned int day, unsigned int month, int year) noexcept { internal_date id{day, month, year}; this->set_value_from_internal(id); }

    std::int64_t get_value_in_julian_day_number() const noexcept { return this->value_; }
    void set_value_in_julian_day_number(std::int64_t value) { this->value_ = value; }

private:
    struct internal_date {
        unsigned int day_;
        unsigned int month_;
        int year_;
    };

    internal_date get_internal() const noexcept {
        long long int a = this->value_ + 32044;
        long long int b = floordiv(4 * a + 3, 146097);
        long long int c = a - floordiv(146097 * b, 4);

        long long int d = floordiv(4 * c + 3, 1461);
        long long int e = c - floordiv(1461 * d, 4);
        long long int m = floordiv(5 * e + 2, 153);

        internal_date id;
        id.day_ = deep::core::adjust_integral<unsigned int>(e - floordiv(153 * m + 2, 5) + 1);
        id.month_ = deep::core::adjust_integral<unsigned int>(m + 3 - 12 * floordiv(m, 10));
        id.year_ = deep::core::adjust_integral<int>(100 * b + d - 4800 + floordiv(m, 10));

        if(id.year_ == 0) ++id.year_;

        return id;
    }

    void set_value_from_internal(const internal_date &id) noexcept {
        std::int64_t a = floordiv(14 - id.month_, 12);
        std::int64_t y = id.year_ + 4800 - a;
        std::int64_t m = id.month_ + (12 * a) - 3;

        this->value_ = id.day_ + floordiv((153 * m) + 2, 5) + (365 * y) + floordiv(y, 4) - floordiv(y, 100) + floordiv(y, 400) - 32045;
    }

    std::int64_t value_ = jd_for_epoch();
};

class DEEPBASE_CORE_VISIBILITY_HIDDEN time_in_msecs
{
public:
    time_in_msecs() = default;

    int get_hour() const noexcept { return this->get_internal().hour_; }
    unsigned int get_minute() const noexcept { return this->get_internal().minute_; }
    unsigned int get_second() const noexcept { return this->get_internal().second_; }
    unsigned int get_milliseconds() const noexcept { return this->get_internal().millisecond_; }
    void get_hms(int *hour, unsigned int *minute, unsigned int *second, unsigned *milliseonds = nullptr) const noexcept {
        internal_time it = this->get_internal();
        if(hour != nullptr) *hour = it.hour_;
        if(minute != nullptr) *minute = it.minute_;
        if(second != nullptr) *second = it.second_;
        if(milliseonds != nullptr) *milliseonds = it.millisecond_;
    }

    void set_hour(int hour) noexcept { internal_time t = this->get_internal(); t.hour_ = hour; this->set_value_from_internal(t); }
    void set_minute(unsigned int minute) noexcept { internal_time t = this->get_internal(); t.minute_ = minute; this->set_value_from_internal(t); }
    void set_second(unsigned int second) noexcept { internal_time t = this->get_internal(); t.second_ = second; this->set_value_from_internal(t); }
    void set_milliseconds(unsigned int milliseconds) noexcept { internal_time t = this->get_internal(); t.millisecond_ = milliseconds; this->set_value_from_internal(t); }
    void set_hms(int hour, unsigned int minute, unsigned int second, unsigned milliseonds = 0) noexcept {
        internal_time it = this->get_internal();
        it.hour_ = hour;
        it.minute_ = minute;
        it.second_ = second;
        it.millisecond_ = milliseonds;
        this->set_value_from_internal(it);
    }

    std::int32_t get_value_in_milliseconds() const noexcept { return this->value_; }
    void set_value_in_milliseconds(std::int32_t value) { this->value_ = value; }

private:

    struct internal_time {
        int hour_;
        unsigned int minute_;
        unsigned int second_;
        unsigned int millisecond_;
    };

    internal_time get_internal() const noexcept {
        internal_time it;

        it.hour_ = this->value_ / 3600000;

        std::int32_t value = this->value_;
        if(value < 0)
            value *= -1;

        it.minute_ = deep::core::adjust_integral<unsigned int>((value % 3600000) / 60000);
        it.second_ = deep::core::adjust_integral<unsigned int>((value / 1000) % 60);
        it.millisecond_ = value % 1000;
        return it;
    }

    void set_value_from_internal(const internal_time &t) {
        this->value_ = 0;
        this->value_ += t.millisecond_;
        this->value_ += t.second_ * 1000;
        this->value_ += t.minute_ * 60 * 1000;

        if(t.hour_ < 0) {
            this->value_ *= -1;
        }

        this->value_ += t.hour_ * 60 * 60 * 1000;

        //this->value_ = deep::core::adjust_integral<std::int32_t>((((t.hour_ * 60 * 60) + (t.minute_ * 60) + t.second_) * 1000) + t.millisecond_);
    }

    std::int32_t value_ = 0;
};

class DEEPBASE_CORE_VISIBILITY_HIDDEN timestamp
{
public:
    timestamp() noexcept : epoch_in_msecs_(0), offset_(0) {}

    std::int64_t get_julian_day() const noexcept {
        std::int64_t jd = jd_for_epoch();
        std::int64_t time = this->epoch_in_msecs_;

        if(deep::core::absolute_number(time) >= msecs_per_day()) {
            jd += (time / msecs_per_day());
            time %= msecs_per_day();
        }

        if(time < 0) {
            jd -= (msecs_per_day() - time - 1) / msecs_per_day();
        }

        return jd;
    }

    std::int32_t get_time_in_msecs() const noexcept {
        std::int64_t time = this->epoch_in_msecs_;

        if(deep::core::absolute_number(time) >= msecs_per_day())
            time %= msecs_per_day();

        if(time < 0) {
            std::int64_t ms = msecs_per_day() - time - 1;
            ms = ms % msecs_per_day();
            return deep::core::adjust_integral<std::int32_t>(msecs_per_day() - ms - 1);
        }

        return deep::core::adjust_integral<std::int32_t>(time);
    }

    std::int32_t get_offset() const noexcept {
        return this->offset_;
    }

    std::int64_t get_msec_since_epoch() const noexcept {
        return this->epoch_in_msecs_ - (this->get_offset() * 1000);
    }

    void set_julian_day(std::int64_t jd) {
        std::int64_t days = jd - jd_for_epoch();
        std::int32_t time = this->get_time_in_msecs();
        this->epoch_in_msecs_ = (days * msecs_per_day()) + time;
    }

    void set_time_in_msecs(std::int32_t time) {
        std::int64_t days = this->get_julian_day() - jd_for_epoch();
        this->epoch_in_msecs_ = (days * msecs_per_day()) + time;
    }

    void set_offset(std::int32_t offset) {
        this->offset_ = offset;
    }

    void set_epoch_in_msecs(std::int64_t epoch_in_msecs) {
        this->epoch_in_msecs_ = epoch_in_msecs;
    }

private:
    std::int64_t epoch_in_msecs_ : 47;
    std::int64_t offset_ : 17;
};

template <typename Derived, typename PublicType, typename PrivateType, bool CanUseTheDefaultStorage = (sizeof(PrivateType) <= sizeof(void *) && alignof(PrivateType) <= alignof(void *))>
struct datetime_pimpl_allocator_impl;

template <typename Derived, typename PublicType, typename PrivateType>
struct datetime_pimpl_allocator_impl<Derived, PublicType, PrivateType, true>
{
    using private_type = PrivateType;

    static auto &get_storage(PublicType *p) noexcept(noexcept(Derived::get_storage_impl(p))) {
        return Derived::get_storage_impl(p);
    }

    static const auto &get_storage(const PublicType *p) noexcept(noexcept(Derived::get_storage_impl(p))) {
        return Derived::get_storage_impl(p);
    }
};

template <typename Derived, typename PublicType, typename PrivateType>
struct datetime_pimpl_allocator_impl<Derived, PublicType, PrivateType, false>
{
private:
    static PrivateType **reinterpret_storage_type(PublicType *d) noexcept {
        return reinterpret_cast<PrivateType **>(&Derived::get_storage_impl(d).s_);
    }

    static PrivateType *const *reinterpret_storage_type(const PublicType *d) noexcept {
        return reinterpret_cast<PrivateType *const *>(&Derived::get_storage_impl(d).s_);
    }

public:
    /*
    * Retornando 'void' aqui para que não seja necessário alocar no construtor padrão.
    * Se for necessário utilizar o valor utilize o deep::core::pimpl::get().
    */
    static void construct(PublicType *d) noexcept
    {
        new (static_cast<void *>(datetime_pimpl_allocator_impl::reinterpret_storage_type(d))) PrivateType *(nullptr);
    }

    static void destruct(PublicType *d) noexcept(std::is_nothrow_destructible<PrivateType>::value)
    {
        PrivateType **pp = datetime_pimpl_allocator_impl::reinterpret_storage_type(d);

        if(*pp != nullptr) {
            using PrivateTypePtr = PrivateType *;

            delete *pp;
            pp->~PrivateTypePtr();

            *pp = nullptr;
        }
    }

    static PrivateType &get(PublicType *d)
    {
        PrivateType **pp = datetime_pimpl_allocator_impl::reinterpret_storage_type(d);

        if(*pp == nullptr)
            *pp = new PrivateType();

        return **pp;
    }

    static const PrivateType &get(const PublicType *d) noexcept
    {
        static const PrivateType sf_shared_private_data{};

        PrivateType *const *pp = datetime_pimpl_allocator_impl::reinterpret_storage_type(d);

        if(*pp == nullptr)
            return sf_shared_private_data;

        return **pp;
    }
};

} /* detail */
DEEPBASE_VERSIONNAMESPACE_END
} /* core */
} /* deep */

#endif /* DEEP_CORE_DETAIL_DATETIME_HPP_INCLUDED */
