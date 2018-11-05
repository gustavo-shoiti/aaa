#include "deep/core/binary_encoding.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/detail/binary_encoding_algorithms.hpp"

struct DEEPBASE_CORE_VISIBILITY_HIDDEN deep::core::binary_encoder::data
{
    std::string result_;
    deep::core::byte_array remaining_;
    deep::core::detail::binary_encoding_algorithm_base * encoding_algorithm_;
};

deep::core::binary_encoder::binary_encoder(deep::core::binary_encoding enc)
{
    this->impl_->encoding_algorithm_ = &deep::core::detail::get_binary_encoding_algorithm(enc);
}

deep::core::binary_encoder::binary_encoder(const deep::core::binary_encoder &) = default;
deep::core::binary_encoder::binary_encoder(binary_encoder &&) = default;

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
    this->impl_->result_ = other.impl_->result_;
    this->impl_->remaining_ = other.impl_->remaining_;
    this->impl_->encoding_algorithm_ = other.impl_->encoding_algorithm_;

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

deep::core::binary_encoder& deep::core::binary_encoder::operator=(deep::core::binary_encoder &&other) = default;
