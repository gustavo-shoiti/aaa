#include "deep/core/stopwatch.hpp"
#include "deep/core/show_message_and_exit.hpp"
#include "deep/core/propagate_const.hpp"

namespace {

struct DEEPBASE_CORE_VISIBILITY_HIDDEN stopwatch_data {
    stopwatch_data() noexcept : start_time_ptr_(nullptr)
    {
    }

    stopwatch_data(const stopwatch_data &other) : start_time_ptr_(nullptr) {
        if(other.start_time_ptr_ != nullptr) {
            this->start_time_ptr_ = new clock_type::time_point(*other.start_time_ptr_);
        }
    }

    stopwatch_data(stopwatch_data &&other) noexcept : start_time_ptr_(nullptr) {
        this->swap(other);
    }

    ~stopwatch_data() {
        if(start_time_ptr_ != nullptr)
            delete start_time_ptr_;
    }

    void swap(stopwatch_data &other) {
        using std::swap;
        swap(this->start_time_ptr_, other.start_time_ptr_);
    }

    stopwatch_data& operator=(const stopwatch_data &other) {
        stopwatch_data tmp{other};
        this->swap(tmp);
        return *this;
    }

    stopwatch_data& operator=(stopwatch_data &&other) noexcept {
        stopwatch_data tmp{std::move(other)};
        this->swap(tmp);
        return *this;
    }
    
    void start() {
        /* Caso o método start() seja chamado sequencialmente sem o slipt(), o atributo 'start_time_ptr_' não será nullptr, */
        /* assim é necessário cancelar a "contagem" anterior e iniciar um nova time_poit */
        this->reset();
        this->start_time_ptr_ = new clock_type::time_point(stopwatch_data::clock_type::now());
    }

    void reset() {
        if(this->start_time_ptr_ != nullptr) {
            delete this->start_time_ptr_;
            this->start_time_ptr_ = nullptr;
        }
    }

    std::chrono::milliseconds split() {
        if(this->start_time_ptr_ == nullptr) {
            deep::core::show_message_and_exit("BUG FOUND! O método start() da classe stopwatch deve ser chamado antes do método split()", 1);
        }

        const auto current_time = stopwatch_data::clock_type::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - *this->start_time_ptr_);

        *this->start_time_ptr_ = current_time;

        return ms;
    }


    using clock_type = std::chrono::steady_clock;
    clock_type::time_point * start_time_ptr_;
};

}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::stopwatch::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<stopwatch_data *>;

    static auto &get_storage(deep::core::stopwatch *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::core::stopwatch *i) noexcept {
        return i->impl_;
    }
};

deep::core::stopwatch::stopwatch()
{
    deep::core::pimpl::construct_on(this, nullptr);
}

deep::core::stopwatch::stopwatch(const deep::core::stopwatch &other)
    : stopwatch()
{
    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new stopwatch_data(*p_other.get());
    }
}

deep::core::stopwatch::stopwatch(deep::core::stopwatch &&other) noexcept
{
    deep::core::pimpl::construct_on(this, nullptr);
    this->swap(other);
}

deep::core::stopwatch::~stopwatch()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::core::stopwatch::start()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new stopwatch_data;

    p->start();
}

void deep::core::stopwatch::reset()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new stopwatch_data;

    p->reset();
}

std::chrono::milliseconds deep::core::stopwatch::split()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new stopwatch_data;

    return p->split();
}

deep::core::stopwatch &deep::core::stopwatch::operator=(const deep::core::stopwatch &other)
{
    deep::core::stopwatch(other).swap(*this);
    return *this;
}

deep::core::stopwatch &deep::core::stopwatch::operator=(deep::core::stopwatch &&other) noexcept
{
    deep::core::stopwatch(std::move(other)).swap(*this);
    return *this;
}

void deep::core::stopwatch::swap(deep::core::stopwatch &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
