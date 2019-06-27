#include "deep/json/array.hpp"
#include "deep/json/value.hpp"

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array::data
{
    data() : begin_{nullptr}, end_{nullptr}, end_cap_{nullptr} {}

    data(const data &other) : begin_{nullptr}, end_{nullptr}, end_cap_{nullptr}
    {
        for (auto i = 0; i < (other.end_ - other.begin_); i++)
            this->construct_at_end(other.begin_[i]);
    }

    data(data &&other) :
        begin_{other.begin_},
        end_{other.end_},
        end_cap_{other.end_cap_}
    {
        other.begin_ = nullptr;
        other.end_ = nullptr;
        other.end_cap_ = nullptr;
    }

    data &operator=(const data &other)
    {
        for (auto i = 0; i < (other.end_ - other.begin_); i++)
            this->construct_at_end(other.begin_[i]);

        return *this;
    }

    data &operator=(data &&other) noexcept
    {
        this->begin_ = std::move(other.begin_);
        this->end_ = std::move(other.end_);
        this->end_cap_ = std::move(other.end_cap_);

        return *this;
    }

    ~data()
    {
        for (auto i = 0; i < (this->end_ - this->begin_); i++)
            this->begin_[i].~value();

        std::free(this->begin_);

        this->begin_ = nullptr;
        this->end_ = nullptr;
        this->end_cap_ = nullptr;
    }

    template <typename T>
    T erase(T it)
    {
        /* 1|2|3|4|5|6 */
        /* 1|2|3|x|5|6 */
        /* 1|2|3|5|x|6 */
        /* 1|2|3|5|6   */

        for (auto i = this->begin_; i != this->end_; i++) {
            if (i == it.operator->()) {
                for (; i != this->end_; i++)
                    std::swap(this->begin_[i - this->begin_- 1], this->begin_[i - this->begin_]);

                this->end_--;
                this->end_->~value();

                break;
            }
        }

        return it;
    }

    template <typename T>
    T erase(T begin_it, T end_it)
    {
        /* 1|2|3|5|6 */
        /* 1|2|x|x|6 */
        /* 1|2|x|6   */
        /* 1|2|6     */

        T it;
        for (auto i = begin_it; i != end_it; i++)
            it = this->erase(i);

        return it;
    }


    template <typename T>
    void construct_at_end(T &&val)
    {
        static_assert (std::is_constructible<deep::json::value, T>::value, "Tipo invalido para a construcao do objeto.");

        if (this->end_ == this->end_cap_)
            this->alloc();

        new(this->end_) deep::json::value(std::forward<T>(val));
        this->end_++;
    }

    void alloc()
    {
        if (this->begin_ == nullptr) {
            this->begin_ = static_cast<deep::json::value *>(std::malloc(sizeof (deep::json::value) * 16));
            this->end_= this->begin_;
            this->end_cap_ = this->begin_ + 16;

        } else {
            std::size_t to_alloc = this->end_cap_ - this->begin_;
            if (to_alloc > 1024)
                to_alloc += 1024;
            else
                to_alloc += to_alloc;

            auto begin_tmp = static_cast<deep::json::value *>(std::malloc(sizeof (deep::json::value) * to_alloc));

            for (auto i = 0; i < (this->end_ - this->begin_); i++)
                new(begin_tmp + i) deep::json::value(std::move(this->begin_[i]));

            auto end_tmp = begin_tmp + (this->end_ - this->begin_);
            auto end_cap_tmp = begin_tmp + to_alloc;

            std::swap(this->begin_, begin_tmp);
            std::swap(this->end_, end_tmp);
            std::swap(this->end_cap_, end_cap_tmp);
        }
    }

    deep::json::value *begin_;
    deep::json::value *end_;
    deep::json::value *end_cap_;
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array::iterator::data
{
    data() {}
    data(deep::json::value* it) : it_(it) {}
    deep::json::value* it_;
};

struct DEEPBASE_JSON_VISIBILITY_HIDDEN deep::json::array_const_iterator::data
{
    data() {}
    data(const deep::json::value* it) : it_(it) {}
    const deep::json::value* it_;
};

deep::json::array::array() = default;
deep::json::array::array(deep::json::array &&) = default;
deep::json::array::array(const deep::json::array &) = default;
deep::json::array::~array() = default;

void deep::json::array::swap(deep::json::array &other) noexcept
{
    std::swap(this->impl_->begin_, other.impl_->begin_);
    std::swap(this->impl_->end_, other.impl_->end_);
    std::swap(this->impl_->end_cap_, other.impl_->end_cap_);
}

std::size_t deep::json::array::size() const
{
    return this->impl_->end_ - this->impl_->begin_;
}

bool deep::json::array::empty() const
{
    return this->impl_->begin_ == this->impl_->end_;
}

deep::json::array::iterator deep::json::array::begin() noexcept
{
    return deep::json::array::iterator(this->impl_->begin_);
}

deep::json::array::iterator deep::json::array::end() noexcept
{
    return deep::json::array::iterator(this->impl_->end_);
}

deep::json::array::const_iterator deep::json::array::begin() const noexcept
{
    return this->cbegin();
}

deep::json::array::const_iterator deep::json::array::end() const noexcept
{
    return this->cend();
}

deep::json::array::const_iterator deep::json::array::cbegin() const noexcept
{
    return deep::json::array::const_iterator(this->impl_->begin_);
}

deep::json::array::const_iterator deep::json::array::cend() const noexcept
{
    return deep::json::array::const_iterator(this->impl_->end_);
}

deep::json::array::reverse_iterator deep::json::array::rbegin() noexcept
{
    return deep::json::array::reverse_iterator(this->end());
}

deep::json::array::reverse_iterator deep::json::array::rend() noexcept
{
    return deep::json::array::reverse_iterator(this->begin());
}

deep::json::array::const_reverse_iterator deep::json::array::rbegin() const noexcept
{
    return this->crbegin();
}

deep::json::array::const_reverse_iterator deep::json::array::rend() const noexcept
{
    return this->crend();
}

deep::json::array::const_reverse_iterator deep::json::array::crbegin() const noexcept
{
    return deep::json::array::const_reverse_iterator(this->cend());
}

deep::json::array::const_reverse_iterator deep::json::array::crend() const noexcept
{
    return deep::json::array::const_reverse_iterator(this->cbegin());
}

void deep::json::array::push_back(const deep::json::value &val)
{
    this->impl_->construct_at_end(val);
}

deep::json::array::iterator deep::json::array::erase(deep::json::array::iterator pos)
{
    if (pos == this->end())
        return this->end();

    return this->impl_->erase(pos);
}

deep::json::array::const_iterator deep::json::array::erase(deep::json::array::const_iterator pos)
{
    if (pos == this->cend())
        return this->cend();

    return this->impl_->erase(pos);
}

deep::json::array::iterator deep::json::array::erase(deep::json::array::iterator begin_pos, deep::json::array::iterator end_pos)
{
    if (begin_pos == this->end())
        return this->end();

    return this->impl_->erase(begin_pos, end_pos);
}

deep::json::array::const_iterator deep::json::array::erase(deep::json::array::const_iterator begin_pos, deep::json::array::const_iterator end_pos)
{
    if (begin_pos == this->cend())
        return this->cend();

    return this->impl_->erase(begin_pos, end_pos);
}

const deep::json::value &deep::json::array::operator[](std::size_t value) const
{
    return this->impl_->begin_[value];
}

deep::json::value &deep::json::array::operator[](std::size_t value)
{
    return this->impl_->begin_[value];
}

deep::json::array &deep::json::array::operator=(const deep::json::array &) = default;
deep::json::array &deep::json::array::operator=(deep::json::array &&) noexcept = default;

/*====================== ITERATOR ========================*/

deep::json::array_iterator::array_iterator() /*noexcept*/ = default;

/* explicit */ deep::json::array_iterator::array_iterator(deep::json::array_iterator::data &&value) noexcept
{
    this->impl_->it_ = std::move(value.it_);
}

deep::json::array_iterator::array_iterator(deep::json::array_iterator &&) noexcept = default;
deep::json::array_iterator::array_iterator(const deep::json::array_iterator &) noexcept = default;
deep::json::array_iterator::~array_iterator() noexcept = default;

deep::json::array_iterator &deep::json::array_iterator::operator++()
{
    ++this->impl_->it_;
    return *this;
}

deep::json::array_iterator &deep::json::array_iterator::operator--()
{
    --this->impl_->it_;
    return *this;
}

deep::json::array_iterator deep::json::array_iterator::operator++(int)
{
    deep::json::array_iterator it(*this);
    ++(*this);
    return it;
}

deep::json::array_iterator deep::json::array_iterator::operator--(int)
{
    deep::json::array_iterator it(*this);
    --(*this);
    return it;
}

deep::json::array_iterator deep::json::array_iterator::operator+(std::size_t n)
{
    return deep::json::array_iterator(this->impl_->it_ + n);
}

deep::json::array_iterator deep::json::array_iterator::operator-(std::size_t n)
{
    return deep::json::array_iterator(this->impl_->it_ - n);
}

deep::json::array_iterator &deep::json::array_iterator::operator+=(std::size_t n)
{
    this->impl_->it_ = this->impl_->it_ + n;
    return *this;
}

deep::json::array_iterator &deep::json::array_iterator::operator-=(std::size_t n)
{
    this->impl_->it_ = this->impl_->it_ - n;
    return *this;
}

bool deep::json::array_iterator::operator==(const deep::json::array_iterator &other)
{
    return (this->impl_->it_ == other.impl_->it_);
}

bool deep::json::array_iterator::operator!=(const deep::json::array_iterator &other)
{
    return !(*this == other);
}

deep::json::array_iterator::const_reference deep::json::array_iterator::operator*() const
{
    return *this->impl_->it_;
}

deep::json::array_iterator::reference deep::json::array_iterator::operator*()
{
    return *this->impl_->it_;
}

deep::json::array_iterator::const_pointer deep::json::array_iterator::operator->() const
{
    return this->impl_->it_;
}

deep::json::array_iterator::pointer deep::json::array_iterator::operator->()
{
    return this->impl_->it_;
}

deep::json::array_iterator &deep::json::array_iterator::operator=(const deep::json::array_iterator &) noexcept = default;
deep::json::array_iterator &deep::json::array_iterator::operator=(deep::json::array_iterator &&) noexcept = default;

/*====================== CONST_ITERATOR ========================*/

deep::json::array_const_iterator::array_const_iterator() /*noexcept*/ = default;

/* explicit */ deep::json::array_const_iterator::array_const_iterator(deep::json::array_const_iterator::data &&obj) noexcept
{
    this->impl_->it_ = std::move(obj.it_);
}

deep::json::array_const_iterator::array_const_iterator(deep::json::array_const_iterator &&) noexcept = default;
deep::json::array_const_iterator::array_const_iterator(const deep::json::array_const_iterator &) noexcept = default;
deep::json::array_const_iterator::~array_const_iterator() noexcept = default;

deep::json::array_const_iterator &deep::json::array_const_iterator::operator++()
{
    ++this->impl_->it_;
    return *this;
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator--()
{
    --this->impl_->it_;
    return *this;
}

deep::json::array_const_iterator deep::json::array_const_iterator::operator++(int)
{
    deep::json::array_const_iterator it(*this);
    ++(*this);
    return it;
}

deep::json::array_const_iterator deep::json::array_const_iterator::operator--(int)
{
    deep::json::array_const_iterator it(*this);
    --(*this);
    return it;
}

deep::json::array_const_iterator deep::json::array_const_iterator::operator+(std::size_t n)
{
    return deep::json::array_const_iterator(this->impl_->it_ + n);
}

deep::json::array_const_iterator deep::json::array_const_iterator::operator-(std::size_t n)
{
    return deep::json::array_const_iterator(this->impl_->it_ - n);
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator+=(std::size_t n)
{
    for (; n != 0; n--)
        (*this)++;

    return *this;
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator-=(std::size_t n)
{
    for (; n != 0; n--)
        (*this)--;

    return *this;
}

bool deep::json::array_const_iterator::operator==(const deep::json::array_const_iterator &other)
{
    return (this->impl_->it_ == other.impl_->it_);
}

bool deep::json::array_const_iterator::operator!=(const deep::json::array_const_iterator &other)
{
    return !(*this == other);
}

deep::json::array_const_iterator::reference deep::json::array_const_iterator::operator*() const
{
    return *this->impl_->it_;
}

deep::json::array_const_iterator::pointer deep::json::array_const_iterator::operator->() const
{
    return this->impl_->it_;
}

deep::json::array_const_iterator &deep::json::array_const_iterator::operator=(const deep::json::array_const_iterator &) noexcept = default;
deep::json::array_const_iterator &deep::json::array_const_iterator::operator=(deep::json::array_const_iterator &&) noexcept = default;
