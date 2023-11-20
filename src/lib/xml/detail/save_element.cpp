#include "deep/xml/detail/save_element.hpp"

#include "deep/xml/result_category.hpp"

#include "deep/core/adjust_integral.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <array>
#include <cstring>

namespace {

class simple_string_reader
{
public:
    explicit simple_string_reader(const char *str, std::size_t size) noexcept : data_(str), size_(size) {}

    inline char get_next_char()
    {
        this->size_--;
        return *this->data_++;
    }

    inline std::size_t get_remaining_size() const noexcept
    {
        return this->size_;
    }

private:
    const char *data_;
    std::size_t size_;
};

class dynamic_buffer
{
    std::size_t size_to_alloc(std::size_t required_size)
    {
        if (required_size > 16384) {
            unsigned long mod = required_size % 16384;
            required_size += 16384 - mod;
            return required_size;
        }

        return 16384;
    }

    char *append(const char *str, std::size_t size, deep::core::result::stack &rs)
    {
        char *tmp = this->buffer_;

        if (this->buffer_ == nullptr) {
            this->allocated_size_ = size_to_alloc(size);
            tmp = static_cast<char *>(std::malloc(this->allocated_size_));

        } else if (size >= this->allocated_size_ - this->buffer_size_) {
            this->allocated_size_ += size_to_alloc(size);
            tmp = static_cast<char *>(std::realloc(this->buffer_, this->allocated_size_));
        }

        if (tmp == nullptr) {
            rs.assign(deep::xml::save_result_code::bad_alloc_t());
            return tmp;
        }

        this->buffer_ = tmp;

        if (this->empty())
            std::memcpy(this->buffer_, str, size);
        else
            std::memcpy(this->buffer_ + buffer_size_, str, size);

        this->buffer_size_ += size;
        return this->buffer_;
    }

public:
    dynamic_buffer() : buffer_(nullptr), buffer_size_{0}, allocated_size_{0} { }

    dynamic_buffer(const dynamic_buffer &) = delete;
    dynamic_buffer(dynamic_buffer &&) = delete;

    ~dynamic_buffer()
    {
        std::free(this->buffer_);
    }

    std::string to_string() const
    {
        return std::string(this->buffer_, this->buffer_size_);
    }

    bool empty() const
    {
        return (this->buffer_size_ == 0);
    }

    char *append(const std::string &str, deep::core::result::stack &rs)
    {
        return this->append(str.c_str(), str.length(), rs);
    }

    char *append(char c, deep::core::result::stack &rs)
    {
        return this->append(&c, 1, rs);
    }

    char *append(const char *s, deep::core::result::stack &rs)
    {
        return this->append(s, std::strlen(s), rs);
    }

#if(WIN32)
    char* append(std::_Array_iterator<char, 9> it, deep::core::result::stack& rs)
    {
        return this->append(it._Unwrapped(), rs);
    }
#endif

    dynamic_buffer &operator=(const dynamic_buffer &) = delete;
    dynamic_buffer &operator=(dynamic_buffer &&) = delete;

private:
    char *buffer_;
    std::size_t buffer_size_;
    std::size_t allocated_size_;
};

void deep_xml_number_to_hex(unsigned int value, dynamic_buffer &buffer, deep::core::result::stack &rs)
{
    const char hex_digits[] = "0123456789ABCDEF";

    std::array<char, 9> array;
    array.fill('\0');

    auto it = array.rbegin() + 1;

    do {
        *it++ = hex_digits[value & 0x0F];
        value >>= 4;
    } while (value > 0);

    buffer.append(it.base(), rs);
}

template <typename T>
std::enable_if_t<std::is_same<deep::core::remove_cvref_t<T>, char>::value && std::is_signed<T>::value, unsigned int> deep_xml_cast_char(T c)
{
    if (c < 0)
        return static_cast<unsigned int>(std::numeric_limits<unsigned char>::max() + c + 1);

    return static_cast<unsigned int>(c);
}

template <typename T>
std::enable_if_t<std::is_same<deep::core::remove_cvref_t<T>, char>::value && std::is_unsigned<T>::value, unsigned int> deep_xml_cast_char(T c)
{
    return c;
}

unsigned int deep_xml_utf8_decoder(simple_string_reader &ssr, deep::core::result::stack &rs)
{
    unsigned int codepoint;
    const unsigned int first_char = deep_xml_cast_char(ssr.get_next_char());

    if ((first_char & 0x80) == 0) {
        codepoint = first_char;

    } else {
        unsigned int continuation_count;

        if ((first_char & 0xE0) == 0xC0) {
            continuation_count = 1;
            codepoint = first_char & 0x1F;

        } else if ((first_char & 0xF0) == 0xE0) {
            continuation_count = 2;
            codepoint = first_char & 0x0F;

        } else if ((first_char & 0xF8) == 0xF0) {
            continuation_count = 3;
            codepoint = first_char & 0x07;

        } else {
            rs.assign(deep::xml::save_result_code::invalid_utf8_character_t(), std::to_string(first_char));
            return {};
        }

        if (ssr.get_remaining_size() < continuation_count) {
            rs.assign(deep::xml::save_result_code::invalid_utf8_sequence_t(), std::to_string(ssr.get_remaining_size()), std::to_string(continuation_count));
            return {};
        }

        for (; continuation_count > 0; continuation_count--) {
            const unsigned int continuation_byte = deep_xml_cast_char(ssr.get_next_char());
            if ((continuation_byte & 0xC0) != 0x80) {
                rs.assign(deep::xml::save_result_code::invalid_utf8_character_t(), std::to_string(continuation_byte));
                return {};
            }

            codepoint <<= 6;
            codepoint |= continuation_byte & 0x3F;
        }
    }

    /* https://www.w3.org/TR/xml/#dt-character */
    if (codepoint == 0x9 || codepoint == 0xA || codepoint == 0xD ||
        (codepoint >= 0x20 && codepoint <=  0xD7FF) ||
        (codepoint >= 0xE000 && codepoint <= 0xFFFD) ||
        (codepoint >= 0x10000 && codepoint <= 0x10FFFF))
    {
        return codepoint;
    }

    rs.assign(deep::xml::save_result_code::invalid_codepoint_t(), std::to_string(codepoint));
    return {};
}

void deep_xml_escape_special_text_codepoint(dynamic_buffer &buffer, unsigned int codepoint, deep::core::result::stack &rs)
{
    switch (codepoint) {
    case 0x22: // QUOTATION MARK
        buffer.append("&quot;", rs);
        break;
    case 0x26: // AMPERSAND
        buffer.append("&amp;", rs);
        break;
    case 0x27: // APOSTROPHE
        buffer.append("&apos;", rs);
        break;
    case 0x3C: // LESS-THAN SIGN
        buffer.append("&lt;", rs);
        break;
    case 0x3E: // GREATER-THAN SIGN
        buffer.append("&gt;", rs);
        break;
    default:
        if (codepoint > 127) {
            buffer.append("&#x", rs);
            if (rs.has_failed())
                return;

            deep_xml_number_to_hex(codepoint, buffer, rs);
            if (rs.has_failed())
                return;

            buffer.append(';', rs);
            if (rs.has_failed())
                return;

        } else {
            buffer.append(static_cast<char>(codepoint), rs);
        }
    }
}

void deep_xml_escape_special_attribute_codepoint(dynamic_buffer &buffer, unsigned int codepoint, deep::core::result::stack &rs)
{
    switch (codepoint) {
    case 0x9: // CHARACTER TABULATION
        buffer.append("&#x9;", rs);
        break;
    case 0xA: // LINE FEED
        buffer.append("&#xA;", rs);
        break;
    case 0xD: // CARRIAGE RETURN
        buffer.append("&#xD;", rs);
        break;
    default:
        deep_xml_escape_special_text_codepoint(buffer, codepoint, rs);
    }
}

void deep_xml_save_attr_value(const std::string &str, dynamic_buffer &buffer, deep::core::result::stack &rs)
{
    simple_string_reader ssr(str.data(), str.length());

    while (ssr.get_remaining_size() > 0) {
        unsigned int codepoint = deep_xml_utf8_decoder(ssr, rs);
        if (rs.has_failed())
            return;

        deep_xml_escape_special_attribute_codepoint(buffer, codepoint, rs);
        if (rs.has_failed())
            return;
    }
}

void deep_xml_save_text(const deep::xml::text &t, dynamic_buffer &buffer, deep::core::result::stack &rs)
{
    std::string str = t.get_contents();
    simple_string_reader ssr(str.data(), str.length());

    while (ssr.get_remaining_size() > 0) {
        unsigned int codepoint = deep_xml_utf8_decoder(ssr, rs);
        if (rs.has_failed())
            return;

        deep_xml_escape_special_text_codepoint(buffer, codepoint, rs);
        if (rs.has_failed())
            return;
    }
}

void deep_xml_get_namespace_prefix_for_name(const deep::xml::namespace_id &ns, dynamic_buffer &buffer, deep::core::result::stack &rs)
{
    if(!ns.get_prefix().empty()) {
        buffer.append(ns.get_prefix(), rs);
        if (rs.has_failed())
            return;

        buffer.append(':', rs);
    }
}

void deep_xml_get_element_name(const deep::xml::element &e, dynamic_buffer &buffer, deep::core::result::stack &rs)
{
    const deep::xml::namespace_id * const ns = e.get_associated_namespace();

    if (ns != nullptr) {
        deep_xml_get_namespace_prefix_for_name(*ns, buffer, rs);
        if (rs.has_failed())
            return;
    }

    buffer.append(e.get_name(), rs);
}

void deep_xml_get_attribute_name(const deep::xml::attribute &attr, dynamic_buffer &buffer, deep::core::result::stack &rs)
{
    const deep::xml::namespace_id * const ns = attr.get_namespace();

    if (ns != nullptr) {
        deep_xml_get_namespace_prefix_for_name(*ns, buffer, rs);
        if (rs.has_failed())
            return;
    }

    buffer.append(attr.get_name(), rs);
}

void deep_xml_save_cdata_section(const deep::xml::cdata_section &cdata, dynamic_buffer &buffer, deep::core::result::stack &rs)
{
    buffer.append("<![CDATA[", rs);
    if (rs.has_failed())
        return;

    buffer.append(cdata.get_contents(), rs);
    if (rs.has_failed())
        return;

    buffer.append("]]>", rs);
    if (rs.has_failed())
        return;
}

void deep_xml_save_node(const deep::xml::node &n, dynamic_buffer &buffer, deep::core::result::stack &rs)
{
    switch(n.get_type()) {
    case deep::xml::node_type::cdata_section:
        deep_xml_save_cdata_section(*n.as_cdata_section(), buffer, rs);
        return;

    case deep::xml::node_type::element: {
        std::string element = deep::xml::detail::deep_xml_save_element(*n.as_element(), rs);
        if (rs.has_failed())
            return;

        buffer.append(element, rs);
        return;
    }
    case deep::xml::node_type::text:
        deep_xml_save_text(*n.as_text(), buffer, rs);
        return;
    }

    deep::core::show_message_and_exit("Valor nao identificado para o enum 'deep::xml::node_type'", 1);
}

}

std::string deep::xml::detail::deep_xml_save_element(const deep::xml::element &e, deep::core::result::stack &rs)
{
    dynamic_buffer buffer;

    auto ensure_begin_start_element = [&]() -> bool {
        if(buffer.empty()) {
            buffer.append('<', rs);
            if (rs.has_failed())
                return false;

            deep_xml_get_element_name(e, buffer, rs);
            return !rs.has_failed();
        }

        return false;
    };

    auto ensure_end_start_element = [&](deep::core::result::stack &rs) -> void {
        if(!buffer.empty())
            buffer.append('>', rs);
    };

    for(const deep::xml::namespace_id &ns : e.get_namespace_range()) {
        ensure_begin_start_element();

        buffer.append(" xmlns", rs);
        if (rs.has_failed())
            return {};

        if (!ns.get_prefix().empty()) {
            buffer.append(':', rs);
            if (rs.has_failed())
                return {};

            buffer.append(ns.get_prefix(), rs);
            if (rs.has_failed())
                return {};
        }

        buffer.append("=\"", rs);
        if (rs.has_failed())
            return {};

        buffer.append(ns.get_uri(), rs);
        if (rs.has_failed())
            return {};

        buffer.append('"', rs);
        if (rs.has_failed())
            return {};
    }

    for(const deep::xml::attribute &attr : e.get_attribute_range()) {
        ensure_begin_start_element();

        buffer.append(' ', rs);
        if (rs.has_failed())
            return {};

        deep_xml_get_attribute_name(attr, buffer, rs);
        if (rs.has_failed())
            return {};

        buffer.append("=\"", rs);
        if (rs.has_failed())
            return {};

        deep_xml_save_attr_value(attr.get_value(), buffer, rs);
        if (rs.has_failed())
            return {};

        buffer.append('"', rs);
        if (rs.has_failed())
            return {};
    }

    ensure_end_start_element(rs);
    if (rs.has_failed())
        return {};

    for (const deep::xml::node &n : e.get_node_range()) {
        if (ensure_begin_start_element()) {
            ensure_end_start_element(rs);
            if (rs.has_failed())
                return {};
        }

        deep_xml_save_node(n, buffer, rs);
        if (rs.has_failed())
            return {};
    }

    if (ensure_begin_start_element()) {
        buffer.append(" />", rs);
        if (rs.has_failed())
            return {};

    } else {
        buffer.append("</", rs);
        if (rs.has_failed())
            return {};

        deep_xml_get_element_name(e, buffer, rs);
        if (rs.has_failed())
            return {};

        buffer.append('>', rs);
        if (rs.has_failed())
            return {};
    }

    return buffer.to_string();
}
