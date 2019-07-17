#include "deep/core/result/argument.hpp"

#include <cstring>
#include <cstdlib>

namespace {

struct DEEPBASE_CORE_VISIBILITY_HIDDEN argument_data : public deep::core::result::argument
{
    using size_type = unsigned char;
    static constexpr argument_data::size_type info_size = 255;
    static constexpr argument_data::size_type maximum_name_length = argument_data::info_size - 2; /* 1 '\0' para o nome e 1 '\0' para o valor */

    bool is_out_of_memory() const noexcept {
        return this == argument_data::get_out_of_memory() || this->name_size_ == argument_data::info_size;
    }

    void mark_as_out_of_memory() noexcept {
        if(this != argument_data::get_out_of_memory())
            this->name_size_ = argument_data::info_size;
    }

    argument_data::size_type name_size_;
    char info_[argument_data::info_size];

    static argument_data *get_out_of_memory() noexcept {
        return &argument_data::dummy_out_of_memory_;
    }

    static argument_data *downcast(deep::core::result::argument *arg) noexcept {
        return static_cast<argument_data *>(arg);
    }

    static const argument_data *downcast(const deep::core::result::argument *arg) noexcept {
        return static_cast<const argument_data *>(arg);
    }

    static argument_data dummy_out_of_memory_;
};

struct DEEPBASE_CORE_VISIBILITY_HIDDEN argument_list_data
{
    explicit argument_list_data() noexcept
        : size_(0), argument_array_(nullptr)
    {
        /*
        * Aqui, quem está errado é o Clang e o GCC. A classe 'argument_data' não é
        * trivial porque todos os construtores/operadores de copia/move são 'deleted'.
        *
        * FIXME: Alterar a implementação da deep::core::result::stack (ou substibui-la pela deep::core::expected<T>)
        */
#if !defined(DEEP_COMPILER_MSVC)
        static_assert(std::is_trivial<argument_data>::value, "O tipo argument_data tem que ser trivial");
#endif
    }

    argument_list_data(argument_list_data &&other) noexcept
        : argument_list_data()
    {
        this->swap(other);
    }

    argument_list_data(const argument_list_data &) = delete;

    ~argument_list_data() {
        if(this->argument_array_ != nullptr && this->argument_array_ != argument_data::get_out_of_memory())
            std::free(this->argument_array_);
    }

    void swap(argument_list_data &other) noexcept {
        using std::swap;

        swap(this->size_, other.size_);
        swap(this->argument_array_, other.argument_array_);
    }

    void set_argument(const std::string &name, const std::string &value) {
        if(this->argument_array_ == nullptr) {
            this->argument_array_ = reinterpret_cast<argument_data *>(std::malloc(sizeof(argument_data)));
            this->size_ = 1;

            if(this->argument_array_ == nullptr) {
                this->argument_array_ = argument_data::get_out_of_memory();
                return;
            }
        } else {
            if(this->argument_array_[this->size_ - 1].is_out_of_memory())
                return;

            std::size_t new_size = this->size_ + 1;

            auto *new_ptr = reinterpret_cast<argument_data *>(std::realloc(this->argument_array_, sizeof(argument_data) * new_size));

            if(new_ptr == nullptr) {
                this->argument_array_[this->size_ - 1].mark_as_out_of_memory();
                return;
            }

            this->size_ = new_size;
            this->argument_array_ = new_ptr;
        }

        auto &arg = this->argument_array_[this->size_ - 1];

        arg.name_size_ = argument_data::maximum_name_length + 1;

        if(arg.name_size_ > name.length())
            arg.name_size_ = static_cast<argument_data::size_type>(name.length()) + 1;

        std::size_t value_size = argument_data::info_size - arg.name_size_;

        if(value_size > value.size())
            value_size = value.size() + 1;

        std::memcpy(arg.info_, name.data(), arg.name_size_ - 1);
        std::memcpy(arg.info_ + arg.name_size_, value.data(), value_size - 1);

        arg.info_[arg.name_size_ - 1] = '\0';
        arg.info_[arg.name_size_ + value_size - 1] = '\0';
    }

    argument_list_data &operator=(argument_list_data &&other) noexcept {
        argument_list_data tmp(std::move(other));
        this->swap(tmp);
        return *this;
    }

    argument_list_data &operator=(const argument_list_data &) = delete;

    std::size_t size_;
    argument_data *argument_array_;

    template <typename T>
    static argument_list_data *construct(T &storage) noexcept {
        argument_list_data::validate_storage(storage);
        return new (static_cast<void *>(&storage)) argument_list_data;
    }

    template <typename T>
    static void destruct(T &storage) noexcept {
        argument_list_data::validate_storage(storage);
        argument_list_data::from_storage(storage)->~argument_list_data();
    }

    template <typename T>
    static argument_list_data *from_storage(T &storage) noexcept {
        argument_list_data::validate_storage(storage);
        return reinterpret_cast<argument_list_data *>(&storage);
    }

    template <typename T>
    static const argument_list_data *from_storage(const T &storage) noexcept {
        argument_list_data::validate_storage(storage);
        return reinterpret_cast<const argument_list_data *>(&storage);
    }

    template <typename T>
    static constexpr void validate_storage(const T &) noexcept {
        static_assert(sizeof(argument_list_data) <= sizeof(T) && alignof(argument_list_data) <= alignof(T), "O tipo informado não é suficiente para armazenar um status_item_node");
    }
};

}

argument_data argument_data::dummy_out_of_memory_{};

/*** argument ***/
const char *deep::core::result::argument::get_name() const noexcept
{
    auto d = argument_data::downcast(this);

    if(d->is_out_of_memory())
        return "out-of-memory";

    return d->info_;
}

const char *deep::core::result::argument::get_value() const noexcept
{
    auto d = argument_data::downcast(this);

    if(d->is_out_of_memory())
        return "Não foi possível alocar memoria para um argumento do result status";

    return d->info_ + d->name_size_;
}

/*** argument_list ***/
deep::core::result::argument_list::argument_list()
{
    argument_list_data::construct(this->impl_);
}

deep::core::result::argument_list::argument_list(deep::core::result::argument_list &&other)
    : argument_list()
{
    this->swap(other);
}

deep::core::result::argument_list::~argument_list()
{
    argument_list_data::destruct(this->impl_);
}

deep::core::result::argument_list::iterator deep::core::result::argument_list::begin() noexcept
{
    return deep::core::result::argument_list::iterator(argument_list_data::from_storage(this->impl_)->argument_array_);
}

deep::core::result::argument_list::const_iterator deep::core::result::argument_list::begin() const noexcept
{
    return this->cbegin();
}

deep::core::result::argument_list::const_iterator deep::core::result::argument_list::cbegin() const noexcept
{
    return deep::core::result::argument_list::iterator(argument_list_data::from_storage(this->impl_)->argument_array_);
}

deep::core::result::argument_list::iterator deep::core::result::argument_list::end() noexcept
{
    auto d = argument_list_data::from_storage(this->impl_);

    return deep::core::result::argument_list::iterator(d->argument_array_ + d->size_);
}

deep::core::result::argument_list::const_iterator deep::core::result::argument_list::end() const noexcept
{
    return this->cend();
}

deep::core::result::argument_list::const_iterator deep::core::result::argument_list::cend() const noexcept
{
    auto d = argument_list_data::from_storage(this->impl_);

    return deep::core::result::argument_list::const_iterator(d->argument_array_ + d->size_);
}

void deep::core::result::argument_list::swap(deep::core::result::argument_list &other) noexcept
{
    argument_list_data::from_storage(this->impl_)->swap(*argument_list_data::from_storage(other.impl_));
}

void deep::core::result::argument_list::set_argument(const std::string &name, const std::string &value)
{
    argument_list_data::from_storage(this->impl_)->set_argument(name, value);
}

deep::core::result::argument_list &deep::core::result::argument_list::operator=(deep::core::result::argument_list &&other)
{
    deep::core::result::argument_list tmp(std::move(other));
    this->swap(tmp);
    return *this;
}

/*** interator ***/
deep::core::result::argument_list::iterator::iterator() noexcept
    : argument_(nullptr)
{
}

deep::core::result::argument_list::iterator::iterator(deep::core::result::argument_list::iterator &&other) noexcept
    : iterator()
{
    this->swap(other);
}

deep::core::result::argument_list::iterator::iterator(const deep::core::result::argument_list::iterator &other) noexcept
    : argument_(other.argument_)
{
}

deep::core::result::argument_list::iterator::~iterator()
{
}

void deep::core::result::argument_list::iterator::swap(deep::core::result::argument_list::iterator &other) noexcept
{
    using std::swap;
    swap(this->argument_, other.argument_);
}

deep::core::result::argument_list::iterator::reference deep::core::result::argument_list::iterator::operator*() const
{
    return *this->argument_;
}

deep::core::result::argument_list::iterator::pointer deep::core::result::argument_list::iterator::operator->() const
{
    return this->argument_;
}

deep::core::result::argument_list::iterator &deep::core::result::argument_list::iterator::operator++()
{
    this->argument_ = argument_data::downcast(this->argument_) + 1;
    return *this;
}

deep::core::result::argument_list::iterator deep::core::result::argument_list::iterator::operator++(int)
{
    deep::core::result::argument_list::iterator it(*this);

    ++(*this);

    return it;
}

deep::core::result::argument_list::iterator &deep::core::result::argument_list::iterator::operator=(deep::core::result::argument_list::iterator &&other) noexcept
{
    deep::core::result::argument_list::iterator tmp(std::move(other));
    this->swap(tmp);
    return *this;
}

deep::core::result::argument_list::iterator &deep::core::result::argument_list::iterator::operator=(const deep::core::result::argument_list::iterator &other) noexcept
{
    deep::core::result::argument_list::iterator tmp(other);
    this->swap(tmp);
    return *this;
}

bool deep::core::result::argument_list::iterator::operator==(const deep::core::result::argument_list::iterator &other) const noexcept
{
    return this->argument_ == other.argument_;
}

bool deep::core::result::argument_list::iterator::operator!=(const deep::core::result::argument_list::iterator &other) const noexcept
{
    return !(*this == other);
}

deep::core::result::argument_list::iterator::iterator(deep::core::result::argument *arg) noexcept
    : argument_(arg)
{
}

/*** const_iterator ***/
deep::core::result::argument_list::const_iterator::const_iterator() noexcept
    : argument_(nullptr)
{
}

deep::core::result::argument_list::const_iterator::const_iterator(const deep::core::result::argument_list::iterator &other) noexcept
    : argument_(other.argument_)
{
}

deep::core::result::argument_list::const_iterator::const_iterator(deep::core::result::argument_list::const_iterator &&other) noexcept
    : const_iterator()
{
    this->swap(other);
}

deep::core::result::argument_list::const_iterator::const_iterator(const deep::core::result::argument_list::const_iterator &other) noexcept
    : argument_(other.argument_)
{
}

deep::core::result::argument_list::const_iterator::~const_iterator()
{
}

void deep::core::result::argument_list::const_iterator::swap(deep::core::result::argument_list::const_iterator &other) noexcept
{
    using std::swap;
    swap(this->argument_, other.argument_);
}

deep::core::result::argument_list::const_iterator::reference deep::core::result::argument_list::const_iterator::operator*() const
{
    return *this->argument_;
}

deep::core::result::argument_list::const_iterator::pointer deep::core::result::argument_list::const_iterator::operator->() const
{
    return this->argument_;
}

deep::core::result::argument_list::const_iterator &deep::core::result::argument_list::const_iterator::operator++()
{
    this->argument_ = argument_data::downcast(this->argument_) + 1;
    return *this;
}

deep::core::result::argument_list::const_iterator deep::core::result::argument_list::const_iterator::operator++(int)
{
    deep::core::result::argument_list::const_iterator it(*this);

    ++(*this);

    return it;
}

deep::core::result::argument_list::const_iterator &deep::core::result::argument_list::const_iterator::operator=(const deep::core::result::argument_list::iterator &other) noexcept
{
    deep::core::result::argument_list::const_iterator tmp(other);
    this->swap(tmp);
    return *this;
}

deep::core::result::argument_list::const_iterator &deep::core::result::argument_list::const_iterator::operator=(deep::core::result::argument_list::const_iterator &&other) noexcept
{
    deep::core::result::argument_list::const_iterator tmp(std::move(other));
    this->swap(tmp);
    return *this;
}

deep::core::result::argument_list::const_iterator &deep::core::result::argument_list::const_iterator::operator=(const deep::core::result::argument_list::const_iterator &other) noexcept
{
    deep::core::result::argument_list::const_iterator tmp(other);
    this->swap(tmp);
    return *this;
}

bool deep::core::result::argument_list::const_iterator::operator==(const deep::core::result::argument_list::const_iterator &other) const noexcept
{
    return this->argument_ == other.argument_;
}

bool deep::core::result::argument_list::const_iterator::operator!=(const deep::core::result::argument_list::const_iterator &other) const noexcept
{
    return !(*this == other);
}

deep::core::result::argument_list::const_iterator::const_iterator(const deep::core::result::argument *arg) noexcept
    : argument_(arg)
{
}
