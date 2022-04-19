#ifndef DEEP_ARCHIVE_WRITER_HPP_INCLUDED
#define DEEP_ARCHIVE_WRITER_HPP_INCLUDED

#include "deep/archive/config.h"
#include "deep/archive/entry.hpp"
#include "deep/archive/filter.hpp"
#include "deep/archive/format.hpp"

#include "deep/core/result/stack.hpp"

#include <vector>
#include <utility>

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class io_device;
class entry_writer;

class DEEPBASE_ARCHIVE_VISIBILITY_CLASS writer
{
public:
    writer() noexcept;
    explicit writer(deep::archive::io_device &dev);
    writer(writer &&other) noexcept;
    writer(const writer &) = delete;
    ~writer();

    void swap(writer &other) noexcept;
    void set_format(deep::archive::format fmt, deep::core::result::stack &rs);
    void add_filter(deep::archive::filter f, deep::core::result::stack &rs);
    void open(deep::core::result::stack &rs);
    deep::archive::entry_writer add_entry(const deep::archive::entry &e, deep::core::result::stack &rs);
    void finish(deep::core::result::stack &rs);

    writer &operator=(writer &&other) noexcept;
    writer &operator=(const writer &) = delete;

private:
    friend deep::archive::entry_writer;

    struct data;

    deep::core::pimpl::container<data> impl_;
};

class DEEPBASE_ARCHIVE_VISIBILITY_CLASS entry_writer
{
public:
    entry_writer() noexcept;
    entry_writer(entry_writer &&other) noexcept;
    entry_writer(const entry_writer &) = delete;
    ~entry_writer();

    void swap(entry_writer &other) noexcept;
    std::size_t write_data(const void *buffer, std::size_t buffer_size, deep::core::result::stack &rs);
    void finish(deep::core::result::stack &rs);

    entry_writer &operator=(entry_writer &&other) noexcept;
    entry_writer &operator=(const entry_writer &) = delete;

private:
    friend deep::archive::writer;

    struct data;

    deep::core::pimpl::container<data> impl_;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

namespace std {

DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN inline void swap(deep::archive::writer &a, deep::archive::writer &b) noexcept(noexcept(a.swap(b)))
{
    a.swap(b);
}

DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN inline void swap(deep::archive::entry_writer &a, deep::archive::entry_writer &b) noexcept(noexcept(a.swap(b)))
{
    a.swap(b);
}

} /* std */

#endif /* DEEP_ARCHIVE_WRITER_HPP_INCLUDED */
