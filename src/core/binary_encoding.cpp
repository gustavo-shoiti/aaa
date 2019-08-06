#include "deep/core/binary_encoding.hpp"
#include "deep/core/adjust_integral.hpp"
#include "deep/core/detail/binary_encoding_algorithms/base64.hpp"
#include "deep/core/detail/binary_encoding_algorithms/hex.hpp"

#include <cstring>

namespace  {

deep::core::pimpl_ptr<deep::core::detail::binary_encoder_impl> get_encoder(deep::core::binary_encoding enc)
{
    switch(enc) {
    case deep::core::binary_encoding::hex:
        return deep::core::pimpl_ptr<deep::core::detail::binary_encoding_algorithms::hex_encoder>(deep::core::in_place_t());

    case deep::core::binary_encoding::base64:
        return deep::core::pimpl_ptr<deep::core::detail::binary_encoding_algorithms::base64_encoder>(deep::core::in_place_t());
    }

    return {};
}

deep::core::pimpl_ptr<deep::core::detail::binary_decoder_impl> get_decoder(deep::core::binary_encoding enc)
{
    switch(enc) {
    case deep::core::binary_encoding::hex:
        return deep::core::pimpl_ptr<deep::core::detail::binary_encoding_algorithms::hex_decoder>(deep::core::in_place_t());

    case deep::core::binary_encoding::base64:
        return deep::core::pimpl_ptr<deep::core::detail::binary_encoding_algorithms::base64_decoder>(deep::core::in_place_t());
    }

    return {};
}

}

/*** encoder ***/
deep::core::binary_encoder::binary_encoder(deep::core::binary_encoding enc) : impl_(get_encoder(enc))
{
}

deep::core::binary_encoder::binary_encoder(const deep::core::binary_encoder &other)
    : impl_(other.impl_->clone())
{
}

deep::core::binary_encoder::~binary_encoder() = default;

void deep::core::binary_encoder::swap(binary_encoder &other) noexcept
{
    using std::swap;
    swap(this->impl_, other.impl_);
}

void deep::core::binary_encoder::add_data(const deep::core::byte_array &bin)
{
    this->add_data(bin.data(), bin.size());
}

void deep::core::binary_encoder::add_data(const unsigned char *data, std::size_t size)
{
    this->impl_->update_encoded_string(deep::core::byte_array(data, data + size));
}

std::string deep::core::binary_encoder::finish()
{
    return this->impl_->finalize_encoded_string();
}

deep::core::binary_encoder &deep::core::binary_encoder::operator=(const deep::core::binary_encoder &other)
{
    deep::core::binary_encoder tmp(other);
    this->swap(tmp);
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
deep::core::binary_decoder::binary_decoder(deep::core::binary_encoding enc) : impl_(get_decoder(enc))
{
}

deep::core::binary_decoder::binary_decoder(const deep::core::binary_decoder &other)
    : impl_(other.impl_->clone())
{
}

deep::core::binary_decoder::~binary_decoder() = default;

void deep::core::binary_decoder::swap(deep::core::binary_decoder &other) noexcept
{
    using std::swap;
    swap(this->impl_, other.impl_);
}

void deep::core::binary_decoder::add_string(deep::core::string_view str)
{
    this->impl_->update_decoded_data(str);
}

void deep::core::binary_decoder::add_string(const char *str, std::size_t length)
{
    this->add_string({str, length});
}

deep::core::byte_array deep::core::binary_decoder::finish()
{
    return this->impl_->finalize_decoded_data();
}

deep::core::binary_decoder &deep::core::binary_decoder::operator=(const deep::core::binary_decoder &other)
{
    deep::core::binary_decoder tmp(other);
    this->swap(tmp);
    return *this;
}

deep::core::byte_array deep::core::binary_decoder::decode(deep::core::binary_encoding enc, string_view str)
{
    deep::core::binary_decoder decoder(enc);

    decoder.add_string(str);

    return decoder.finish();
}

deep::core::byte_array deep::core::binary_decoder::decode(deep::core::binary_encoding enc, const char *str, std::size_t length)
{
    return deep::core::binary_decoder::decode(enc, {str, length});
}
