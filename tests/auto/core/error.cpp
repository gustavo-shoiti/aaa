#include "deep/core/error.hpp"

#include "gtest/gtest.h"

namespace {

struct test_error_data : deep::core::base_error_data
{
    test_error_data(int c) noexcept : n_(c) {}

    int n_;
};

class test_error
{
public:

private:
    friend inline void tag_invoke(DEEP_CORE_TAG_T(deep::core::from_specific_error), const deep::core::error_data_handler *&handler, deep::core::base_error_data *&data, const test_error &t)
    {
        data = new test_error_data(t.code_);
        handler = &test_error::s_test_error_handler;
    }

    friend inline bool tag_invoke(DEEP_CORE_TAG_T(deep::core::is_specific_error<test_error>), const deep::core::error_data_handler *handler, const deep::core::base_error_data *) noexcept
    {
        return handler == &test_error::s_test_error_handler;
    }

    friend inline test_error tag_invoke(DEEP_CORE_TAG_T(deep::core::to_specific_error<test_error>), const deep::core::error_data_handler *, const deep::core::base_error_data *data) noexcept
    {
        test_error e;

        if(data != nullptr)
            e.code_ = static_cast<const test_error_data *>(data)->n_;

        return e;
    }

    int code_;
    static const deep::core::error_data_handler s_test_error_handler;
};

}

const deep::core::error_data_handler test_error::s_test_error_handler = {
    [](deep::core::base_error_data *&target, const deep::core::base_error_data *source) {
        if(source == nullptr)
            target = nullptr;
        else
            target = new test_error_data(*static_cast<const test_error_data *>(source));
    },
    [](deep::core::base_error_data *&data) {
        if(data != nullptr) {
            delete static_cast<test_error_data *>(data);
            data = nullptr;
        }
    },
    [](const deep::core::base_error_data *data) -> std::string {
        if(data == nullptr)
            return {};

        switch(static_cast<const test_error_data *>(data)->n_) {
        case 1:
            return "ajsdhjahjkdsad";

        case 2:
            return "jqjewqhjkehjkqhqew";

        case 3:
            return "bnakl gganglkasnfsdanf dsajnfd ";

        default:
            break;
        }

        return "unknown code: " + std::to_string(static_cast<const test_error_data *>(data)->n_);
    }
};

TEST(ErrorTest, CanBeContructedFromACustomErrorType)
{
    deep::core::error e = test_error();

    auto s = e.get_message();

    e.is<test_error>();

    auto t = e.to<test_error>();

    (void) t;
}
