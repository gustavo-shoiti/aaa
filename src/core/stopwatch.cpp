#include "deepfw/core/stopwatch.hpp"

namespace {

struct stopwatch_data {
    using clock_type = std::chrono::steady_clock;

    clock_type::time_point start_time_;
};

void deepfw_stopwatch_ensure_data_created(stopwatch_data *&data)
{
    if(data == nullptr)
        data = new stopwatch_data{};
}

}

deepfw::core::bad_split_call::bad_split_call()
{
}

deepfw::core::bad_split_call::~bad_split_call() noexcept
{
}

const char *deepfw::core::bad_split_call::what() const noexcept
{
    return "bad_split_call";
}

DEEPFW_DEFINE_PIMPL(deepfw::core::stopwatch, stopwatch_data *)

deepfw::core::stopwatch::stopwatch() noexcept(noexcept(deepfw::core::pimpl::construct_data(std::declval<deepfw::core::stopwatch *>(), nullptr)))
{
    deepfw::core::pimpl::construct_data(this, nullptr);
}

deepfw::core::stopwatch::stopwatch(deepfw::core::stopwatch &&other) noexcept
    : deepfw::core::stopwatch()
{
    this->swap(other);
}

deepfw::core::stopwatch::stopwatch(const deepfw::core::stopwatch &other)
{
    const stopwatch_data * const &other_d = deepfw::core::pimpl::get_data(&other);

    if(other_d != nullptr)
        deepfw::core::pimpl::construct_data(this, new stopwatch_data{*other_d});
    else
        deepfw::core::pimpl::construct_data(this, nullptr);
}

deepfw::core::stopwatch::~stopwatch()
{
    {
        DEEPFW_D(this);

        if(d != nullptr)
            delete d;
    }

    deepfw::core::pimpl::destruct_data(this);
}

void deepfw::core::stopwatch::start()
{
    DEEPFW_D(this);

    deepfw_stopwatch_ensure_data_created(d);

    d->start_time_ = stopwatch_data::clock_type::now();
}

void deepfw::core::stopwatch::reset()
{
    DEEPFW_D(this);

    if(d != nullptr)
        d->start_time_ = stopwatch_data::clock_type::time_point{};
}

std::chrono::milliseconds deepfw::core::stopwatch::split()
{
    DEEPFW_D(this);

    if(d == nullptr) {
        throw deepfw::core::bad_split_call();
    }

    const auto current_time = stopwatch_data::clock_type::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - d->start_time_);

    d->start_time_ = current_time;

    return ms;
}

void deepfw::core::stopwatch::swap(deepfw::core::stopwatch &other) noexcept
{
    using std::swap;
    swap(deepfw::core::pimpl::get_data(this), deepfw::core::pimpl::get_data(&other));
}

deepfw::core::stopwatch &deepfw::core::stopwatch::operator=(deepfw::core::stopwatch &&other) noexcept
{
    deepfw::core::stopwatch tmp{std::move(other)};
    this->swap(tmp);
    return *this;
}

deepfw::core::stopwatch &deepfw::core::stopwatch::operator=(const deepfw::core::stopwatch &other)
{
    const stopwatch_data * const &other_d = deepfw::core::pimpl::get_data(&other);

    if(other_d == nullptr) {
        this->reset();
    } else {
        DEEPFW_D(this);

        deepfw_stopwatch_ensure_data_created(d);

        d->start_time_ = other_d->start_time_;
    }

    return *this;
}

