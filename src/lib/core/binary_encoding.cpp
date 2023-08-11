#include "deep/core/binary_encoding.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/detail/binary_encoding_algorithms.hpp"
#include "deep/core/propagate_const.hpp"

#include <cstring>


/*** encoder ***/
namespace {

struct DEEPBASE_CORE_VISIBILITY_HIDDEN binary_encoder_data
{
    binary_encoder_data()
    {
    }

    binary_encoder_data(const binary_encoder_data &other)
        : result_(other.result_),
          remaining_(other.remaining_),
          encoding_algorithm_(other.encoding_algorithm_)
    {
    }

    ~binary_encoder_data()
    {
    }

    binary_encoder_data &operator=(const binary_encoder_data &other)
    {
        this->result_ = other.result_;
        this->remaining_ = other.remaining_;
        this->encoding_algorithm_ = other.encoding_algorithm_;

        return *this;
    }

    std::string result_;
    deep::core::byte_array remaining_;
    deep::core::detail::binary_encoding_algorithm_base *encoding_algorithm_;
};

}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::binary_encoder::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<binary_encoder_data *>;

    static auto &get_storage(deep::core::binary_encoder *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::core::binary_encoder *i) noexcept {
        return i->impl_;
    }
};

deep::core::binary_encoder::binary_encoder(deep::core::binary_encoding enc)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p = deep::core::pimpl::get(this);
    p = new binary_encoder_data;

    p->encoding_algorithm_ = &deep::core::detail::get_binary_encoding_algorithm(enc);
}

deep::core::binary_encoder::binary_encoder(const deep::core::binary_encoder &other)
{
    deep::core::pimpl::construct_on(this, nullptr);

    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new binary_encoder_data(*p_other.get());
    }
}

deep::core::binary_encoder::~binary_encoder()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::core::binary_encoder::add_data(const deep::core::byte_array &bin)
{
    this->add_data(bin.data(), bin.size());
}

void deep::core::binary_encoder::add_data(const unsigned char *data, std::size_t size)
{
    unsigned int vec_size = 0;
    deep::core::detail::binary_encoding_algorithm_base::data_vector vec[2];

    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        p = new binary_encoder_data;

    if(!p->remaining_.empty()) {
        vec[0].ptr_ = p->remaining_.data();
        vec[0].size_ = p->remaining_.size();

        vec_size++;
    }

    vec[vec_size].ptr_ = data;
    vec[vec_size].size_ = size;

    vec_size++;

    p->remaining_ = p->encoding_algorithm_->update_encoded_string(p->result_, vec, vec_size);
}

std::string deep::core::binary_encoder::finish()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
       return {};

    return p->encoding_algorithm_->finalize_encoded_string(p->result_,p->remaining_);
}

deep::core::binary_encoder &deep::core::binary_encoder::operator=(const deep::core::binary_encoder &other)
{
    deep::core::binary_encoder(other).swap(*this);
    return *this;
}

std::string deep::core::binary_encoder::encode(deep::core::binary_encoding enc, const deep::core::byte_array &bin)
{
    return deep::core::binary_encoder::encode(enc, bin.data(), bin.size());
}

std::string deep::core::binary_encoder::encode(deep::core::binary_encoding enc, const unsigned char *data, std::size_t size)
{
    deep::core::binary_encoder encoder(enc);

    encoder.add_data(data, size);

    return encoder.finish();
}

void deep::core::binary_encoder::swap(deep::core::binary_encoder &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}

/*** decoder ***/
namespace {
    
struct DEEPBASE_CORE_VISIBILITY_HIDDEN binary_decoder_data
{
    binary_decoder_data()
    {
    }

    binary_decoder_data(const binary_decoder_data &other)
        : remaining_(other.remaining_),
          result_(other.result_),
          encoding_algorithm_(other.encoding_algorithm_)
    {
    }

    ~binary_decoder_data()
    {
    }

    binary_decoder_data &operator=(const binary_decoder_data &other)
    {
        this->result_ = other.result_;
        this->remaining_ = other.remaining_;
        this->encoding_algorithm_ = other.encoding_algorithm_;

        return *this;
    }

    std::string remaining_;
    deep::core::byte_array result_;
    deep::core::detail::binary_encoding_algorithm_base *encoding_algorithm_;
};


}

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::binary_decoder::pimpl_allocator_type
{
    using private_type = deep::core::propagate_const<binary_decoder_data *>;

    static auto &get_storage(deep::core::binary_decoder *i) noexcept {
        return i->impl_;
    }

    static const auto &get_storage(const deep::core::binary_decoder *i) noexcept {
        return i->impl_;
    }
};

deep::core::binary_decoder::binary_decoder(deep::core::binary_encoding enc)
{
    deep::core::pimpl::construct_on(this, nullptr);
    auto &p = deep::core::pimpl::get(this);
    p = new binary_decoder_data;

    p->encoding_algorithm_ = &deep::core::detail::get_binary_encoding_algorithm(enc);
}

deep::core::binary_decoder::binary_decoder(const deep::core::binary_decoder &other)
{
    deep::core::pimpl::construct_on(this, nullptr);

    auto &p_other = deep::core::pimpl::get(&other);
    if (p_other != nullptr) {
        auto &p = deep::core::pimpl::get(this);
        p = new binary_decoder_data(*p_other.get());
    }
}

deep::core::binary_decoder::~binary_decoder()
{
    auto &p = deep::core::pimpl::get(this);
    if (p != nullptr) {
        delete p.get();
        p = nullptr;
    }

    deep::core::pimpl::destruct_on(this);
}

void deep::core::binary_decoder::add_string(const std::string &str)
{
    this->add_string(str.data(), str.length());
}

void deep::core::binary_decoder::add_string(const char *str)
{
    this->add_string(str, std::strlen(str));
}

void deep::core::binary_decoder::add_string(const char *str, std::size_t length)
{
    unsigned int vec_size = 0;
    deep::core::detail::binary_encoding_algorithm_base::string_vector vec[2];

    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return;

    if(!p->remaining_.empty()) {
        vec[0].ptr_ = p->remaining_.data();
        vec[0].length_ = p->remaining_.length();

        vec_size++;
    }

    vec[vec_size].ptr_ = str;
    vec[vec_size].length_ = length;

    vec_size++;

    p->remaining_ = p->encoding_algorithm_->update_decoded_data(p->result_, vec, vec_size);
}

deep::core::byte_array deep::core::binary_decoder::finish()
{
    auto &p = deep::core::pimpl::get(this);
    if (p == nullptr)
        return {};

    return p->encoding_algorithm_->finalize_decoded_data(p->result_, p->remaining_);
}

deep::core::binary_decoder &deep::core::binary_decoder::operator=(const deep::core::binary_decoder &other)
{
    deep::core::binary_decoder(other).swap(*this);
    return *this;
}

deep::core::byte_array deep::core::binary_decoder::decode(deep::core::binary_encoding enc, const std::string &str)
{
    return deep::core::binary_decoder::decode(enc, str.data(), str.length());
}

deep::core::byte_array deep::core::binary_decoder::decode(deep::core::binary_encoding enc, const char *str)
{
    return deep::core::binary_decoder::decode(enc, str, std::strlen(str));
}

deep::core::byte_array deep::core::binary_decoder::decode(deep::core::binary_encoding enc, const char *str, std::size_t length)
{
    deep::core::binary_decoder decoder(enc);

    decoder.add_string(str, length);

    return decoder.finish();
}

void deep::core::binary_decoder::swap(deep::core::binary_decoder &other) noexcept
{
    std::swap(deep::core::pimpl::get(this), deep::core::pimpl::get(&other));
}
