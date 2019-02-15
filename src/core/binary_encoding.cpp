#include "deep/core/binary_encoding.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/detail/binary_encoding_algorithms.hpp"

#include <cstring>

/*** encoder ***/
struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::binary_encoder::data
{
    data()
    {
    }

    data(const data &other)
        : result_(other.result_),
          remaining_(other.remaining_),
          encoding_algorithm_(other.encoding_algorithm_)
    {
    }

    ~data()
    {
    }

    data &operator=(const data &other)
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

deep::core::binary_encoder::binary_encoder(deep::core::binary_encoding enc)
{
    this->impl_->encoding_algorithm_ = &deep::core::detail::get_binary_encoding_algorithm(enc);
}

deep::core::binary_encoder::binary_encoder(const deep::core::binary_encoder &other)
    : impl_(*other.impl_)
{
}

deep::core::binary_encoder::~binary_encoder()
{
}

void deep::core::binary_encoder::add_data(const deep::core::byte_array &bin)
{
    this->add_data(bin.data(), bin.size());
}

void deep::core::binary_encoder::add_data(const unsigned char *data, std::size_t size)
{
    unsigned int vec_size = 0;
    deep::core::detail::binary_encoding_algorithm_base::data_vector vec[2];

    if(!this->impl_->remaining_.empty()) {
        vec[0].ptr_ = this->impl_->remaining_.data();
        vec[0].size_ = this->impl_->remaining_.size();

        vec_size++;
    }

    vec[vec_size].ptr_ = data;
    vec[vec_size].size_ = size;

    vec_size++;

    this->impl_->remaining_ = this->impl_->encoding_algorithm_->update_encoded_string(this->impl_->result_, vec, vec_size);
}

std::string deep::core::binary_encoder::finish()
{
    return this->impl_->encoding_algorithm_->finalize_encoded_string(this->impl_->result_, this->impl_->remaining_);
}

deep::core::binary_encoder &deep::core::binary_encoder::operator=(const deep::core::binary_encoder &other)
{
    *this->impl_ = *other.impl_;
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

/*** decoder ***/
struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::binary_decoder::data
{
    data()
    {
    }

    data(const data &other)
        : remaining_(other.remaining_),
          result_(other.result_),
          encoding_algorithm_(other.encoding_algorithm_)
    {
    }

    ~data()
    {
    }

    data &operator=(const data &other)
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

deep::core::binary_decoder::binary_decoder(deep::core::binary_encoding enc)
{
    this->impl_->encoding_algorithm_ = &deep::core::detail::get_binary_encoding_algorithm(enc);
}

deep::core::binary_decoder::binary_decoder(const deep::core::binary_decoder &other)
    : impl_(*other.impl_)
{
}

deep::core::binary_decoder::~binary_decoder()
{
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

    if(!this->impl_->remaining_.empty()) {
        vec[0].ptr_ = this->impl_->remaining_.data();
        vec[0].length_ = this->impl_->remaining_.length();

        vec_size++;
    }

    vec[vec_size].ptr_ = str;
    vec[vec_size].length_ = length;

    vec_size++;

    this->impl_->remaining_ = this->impl_->encoding_algorithm_->update_decoded_data(this->impl_->result_, vec, vec_size);
}

deep::core::byte_array deep::core::binary_decoder::finish()
{
    return this->impl_->encoding_algorithm_->finalize_decoded_data(this->impl_->result_, this->impl_->remaining_);
}

deep::core::binary_decoder &deep::core::binary_decoder::operator=(const deep::core::binary_decoder &other)
{
    *this->impl_ = *other.impl_;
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
