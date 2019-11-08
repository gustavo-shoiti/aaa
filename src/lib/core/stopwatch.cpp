#include "deep/core/stopwatch.hpp"
#include "deep/core/show_message_and_exit.hpp"

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::stopwatch::data {
    data() noexcept : start_time_ptr_(nullptr)
    {
    }

    data(const data &other) : start_time_ptr_(nullptr) {
        if(other.start_time_ptr_ != nullptr) {
            this->start_time_ptr_ = new clock_type::time_point(*other.start_time_ptr_);
        }
    }

    data(data &&other) noexcept : start_time_ptr_(nullptr) {
        this->swap(other);
    }

    ~data() {
        if(start_time_ptr_ != nullptr)
            delete start_time_ptr_;
    }

    void start() {
        /* Caso o método start() seja chamado sequencialmente sem o slipt(), o atributo 'start_time_ptr_' não será nullptr, */
        /* assim é necessário cancelar a "contagem" anterior e iniciar um nova time_poit */
        this->reset();
        this->start_time_ptr_ = new clock_type::time_point(deep::core::stopwatch::data::clock_type::now());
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

        const auto current_time = deep::core::stopwatch::data::clock_type::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - *this->start_time_ptr_);

        *this->start_time_ptr_ = current_time;

        return ms;
    }

    void swap(data &other) {
        using std::swap;
        swap(this->start_time_ptr_, other.start_time_ptr_);
    }

    data& operator=(const data &other) {
        data tmp{other};
        this->swap(tmp);
        return *this;
    }

    data& operator=(data &&other) noexcept {
        data tmp{std::move(other)};
        this->swap(tmp);
        return *this;
    }

    using clock_type = std::chrono::steady_clock;
    clock_type::time_point * start_time_ptr_;
};

deep::core::stopwatch::stopwatch() = default;
deep::core::stopwatch::stopwatch(deep::core::stopwatch &&) noexcept = default;
deep::core::stopwatch::stopwatch(const deep::core::stopwatch &) = default;
deep::core::stopwatch::~stopwatch() = default;

void deep::core::stopwatch::start()
{
    this->impl_->start();
}

void deep::core::stopwatch::reset()
{
    this->impl_->reset();
}

std::chrono::milliseconds deep::core::stopwatch::split()
{
    return this->impl_->split();
}

void deep::core::stopwatch::swap(deep::core::stopwatch &other) noexcept
{
    this->impl_->swap(*other.impl_);
}

deep::core::stopwatch &deep::core::stopwatch::operator=(deep::core::stopwatch &&other) noexcept = default;
deep::core::stopwatch &deep::core::stopwatch::operator=(const deep::core::stopwatch &other) = default;

