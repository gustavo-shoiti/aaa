#ifndef DEEP_ARCHIVE_IODEVICE_HPP_INCLUDED
#define DEEP_ARCHIVE_IODEVICE_HPP_INCLUDED

#include "deep/archive/config.hpp"

#include "deep/core/result/status.hpp"

namespace deep {
namespace archive {
DEEPBASE_VERSIONNAMESPACE_BEGIN

class DEEPBASE_ARCHIVE_VISIBILITY_CLASS io_device
{
public:
    enum class open_mode : unsigned int {
        read_only  = 0x0001,
        write_only = 0x0002,
        text       = 0x0004,

        /* common combinations */
        read_write = read_only | write_only
    };

    io_device();
    io_device(io_device &&other) noexcept;
    io_device(const io_device &) = delete;
    virtual ~io_device();

    virtual void open(deep::archive::io_device::open_mode mode, deep::core::result::status &rs) = 0;
    virtual std::size_t read(void *buffer, std::size_t buffer_size, deep::core::result::status &rs) = 0;
    virtual std::size_t write(const void *buffer, std::size_t buffer_size, deep::core::result::status &rs) = 0;
    virtual void close() = 0;

    io_device &operator=(io_device &&other) noexcept;
    io_device &operator=(const io_device &) = delete;
};

DEEPBASE_VERSIONNAMESPACE_END
} /* archive */
} /* deep */

#endif /* DEEP_ARCHIVE_IODEVICE_HPP_INCLUDED */
