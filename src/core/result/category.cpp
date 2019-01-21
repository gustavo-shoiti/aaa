#include "deep/core/result/category.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <type_traits>
#include <climits>
#include <cstring>
#include <array>

deep::core::result::category::~category()
{
}

bool deep::core::result::category::operator==(const deep::core::result::category &other) const noexcept
{
    return this == &other;
}

bool deep::core::result::category::operator!=(const deep::core::result::category &other) const noexcept
{
    return !(*this == other);
}

void deep::core::result::category::show_invalid_value_message_and_exit(int value) const
{
    static const char hex_digits[] = "0123456789ABCDEF";
    static const char message_prefix[] = "Invalid status code value: 0x";
    static constexpr std::size_t message_prefix_length = std::extent<decltype(message_prefix)>::value - 1;
    static constexpr std::size_t category_name_max_length = 32;

    auto unsigned_value = static_cast<std::make_unsigned_t<decltype(value)>>(value);
    static constexpr std::size_t hex_code_length = ((sizeof(unsigned_value) * CHAR_BIT) / 4) + ((CHAR_BIT % 4) ? 1 : 0);

    std::array<char, message_prefix_length + hex_code_length + category_name_max_length + 1> buffer;

    char * const buffer_begin_ptr = buffer.data();
    char * const buffer_end_ptr = buffer.data() + buffer.size();
    char * const hex_value_begin_ptr = buffer_begin_ptr + message_prefix_length;
    char * const category_name_begin_ptr = hex_value_begin_ptr + hex_code_length + 2; // " ("
    char * const category_name_end_ptr = buffer_end_ptr - 3; // ")\n\0"

    std::memcpy(buffer_begin_ptr, message_prefix, message_prefix_length);

    for(char *hex_ptr = hex_value_begin_ptr + hex_code_length - 1; hex_ptr >= hex_value_begin_ptr; --hex_ptr) {
        *hex_ptr = hex_digits[unsigned_value & 0x0F];
        unsigned_value >>= 4;
    }

    char *target_category_name = category_name_begin_ptr;
    const char *source_category_name = this->get_name();

    while(target_category_name < category_name_end_ptr && *source_category_name != '\0') {
        *target_category_name++ = *source_category_name++;
    }

    std::memcpy(category_name_begin_ptr - 2, " (", 2);
    std::memcpy(target_category_name, ")\n\0", 3);

    deep::core::show_message_and_exit(buffer.data(), 1);
}
