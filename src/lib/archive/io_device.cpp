#include "deep/archive/io_device.hpp"

deep::archive::io_device::io_device() = default;
deep::archive::io_device::io_device(deep::archive::io_device &&) noexcept = default;
deep::archive::io_device::~io_device() = default;

deep::archive::io_device &deep::archive::io_device::operator=(deep::archive::io_device &&) noexcept = default;
