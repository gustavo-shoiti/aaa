#include "deepfw/core/binary_encoding.hpp"
#include "deepfw/core/adjust_integral.hpp"
#include "deepfw/core/detail/binary_encoding_algorithms.hpp"

deepfw::core::binary_encoder::binary_encoder(deepfw::core::binary_encoding enc)
    : encoding_algorithm_(&deepfw::core::detail::get_binary_encoding_algorithm(enc))
{
}

deepfw::core::binary_encoder::binary_encoder(const deepfw::core::binary_encoder &other)
    : result_(other.result_),
      remaining_(other.remaining_),
      encoding_algorithm_(other.encoding_algorithm_)
{
}

deepfw::core::binary_encoder::~binary_encoder()
{
}

void deepfw::core::binary_encoder::add_data(const deepfw::core::byte_array &bin)
{
    this->add_data(bin.data(), bin.size());
}

void deepfw::core::binary_encoder::add_data(const unsigned char *data, unsigned long size)
{
    unsigned int vec_size = 0;
    deepfw::core::detail::binary_encoding_algorithm_base::data_vector vec[2];

    if(!this->remaining_.empty()) {
        vec[0].ptr_ = this->remaining_.data();
        vec[0].size_ = this->remaining_.size();

        vec_size++;
    }

    vec[vec_size].ptr_ = data;
    vec[vec_size].size_ = size;

    vec_size++;

    this->remaining_ = this->encoding_algorithm_->update_encoded_string(this->result_, vec, vec_size);
}

std::string deepfw::core::binary_encoder::finish()
{
    return this->encoding_algorithm_->finalize_encoded_string(this->result_, this->remaining_);
}

deepfw::core::binary_encoder &deepfw::core::binary_encoder::operator=(const deepfw::core::binary_encoder &other)
{
    this->result_ = other.result_;
    this->remaining_ = other.remaining_;
    this->encoding_algorithm_ = other.encoding_algorithm_;

    return *this;
}

std::string deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding enc, const deepfw::core::byte_array &bin)
{
    return deepfw::core::binary_encoder::encode(enc, bin.data(), bin.size());
}

std::string deepfw::core::binary_encoder::encode(deepfw::core::binary_encoding enc, const unsigned char *data, unsigned long size)
{
    deepfw::core::binary_encoder encoder(enc);

    encoder.add_data(data, size);

    return encoder.finish();
}
