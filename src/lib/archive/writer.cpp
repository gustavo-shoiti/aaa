#include "deep/archive/writer.hpp"
#include "deep/archive/error.hpp"
#include "deep/archive/io_device.hpp"
#include "deep/archive/detail/helper.hpp"

#include "deep/core/adjust_integral.hpp"

#include <archive.h>
#include <archive_entry.h>

#include <memory>
#include <ctime>

namespace {

void deep_archive_set_entry_type(::archive_entry *entry, deep::archive::entry_type type, deep::core::result::stack &rs)
{
    switch(type) {
    case deep::archive::entry_type::directory:
        ::archive_entry_set_filetype(entry, AE_IFDIR);
        return;

    case deep::archive::entry_type::regular_file:
        ::archive_entry_set_filetype(entry, AE_IFREG);
        return;
    }

    rs.assign(deep::archive::result_code::invalid_entry_type_t());
}

void deep_archive_set_entry_permissions(::archive_entry *entry, const deep::core::flags<deep::archive::entry_permission> &permissions)
{
#if defined(DEEP_OS_WINDOWS)
    unsigned short int m = 0;

    if(permissions & deep::archive::entry_permission::owner_execute)
        m |= 0100;

    if(permissions & deep::archive::entry_permission::owner_write)
        m |= 0200;

    if(permissions & deep::archive::entry_permission::owner_read)
        m |= 0400;

    if(permissions & deep::archive::entry_permission::group_execute)
        m |= 0010;

    if(permissions & deep::archive::entry_permission::group_write)
        m |= 0020;

    if(permissions & deep::archive::entry_permission::group_read)
        m |= 0040;

    if(permissions & deep::archive::entry_permission::others_execute)
        m |= 0001;

    if(permissions & deep::archive::entry_permission::others_write)
        m |= 0002;

    if(permissions & deep::archive::entry_permission::others_read)
        m |= 0004;
#else
    mode_t m = 0;

    if(permissions & deep::archive::entry_permission::owner_execute)
        m |= S_IXUSR;

    if(permissions & deep::archive::entry_permission::owner_write)
        m |= S_IWUSR;

    if(permissions & deep::archive::entry_permission::owner_read)
        m |= S_IRUSR;

    if(permissions & deep::archive::entry_permission::group_execute)
        m |= S_IXGRP;

    if(permissions & deep::archive::entry_permission::group_write)
        m |= S_IWGRP;

    if(permissions & deep::archive::entry_permission::group_read)
        m |= S_IRGRP;

    if(permissions & deep::archive::entry_permission::others_execute)
        m |= S_IXOTH;

    if(permissions & deep::archive::entry_permission::others_write)
        m |= S_IWOTH;

    if(permissions & deep::archive::entry_permission::others_read)
        m |= S_IROTH;
#endif

    ::archive_entry_set_perm(entry, m);
}

template <typename Func>
std::enable_if_t<
    deep::core::is_invocable<Func, ::archive_entry *, std::time_t, long>::value
> deep_archive_set_entry_datetime(::archive_entry *entry, const deep::core::datetime &datetime, Func &&set_date)
{
    const long long int ms_epoch = datetime.to_msecs_since_epoch();

    long nsecs = (ms_epoch % 1000) * 1000000;
    std::time_t secs = ms_epoch / 1000;

    set_date(entry, secs, nsecs);
}

::archive_entry *construct_archive_entry(const deep::archive::entry &e, deep::core::result::stack &rs)
{
    ::archive_entry *entry = ::archive_entry_new();

    if(entry == nullptr) {
        rs.assign(deep::archive::result_code::cannot_allocate_entry_t());
        return nullptr;
    }

    ::archive_entry_set_pathname(entry, e.get_name().data());
    ::archive_entry_set_size(entry, deep::core::adjust_integral<long long>(e.get_size()));

    deep_archive_set_entry_type(entry, e.get_type(), rs);

    if(rs.has_failed())
        return nullptr;

    deep_archive_set_entry_permissions(entry, e.get_permissions());
    deep_archive_set_entry_datetime(entry, e.get_access_time(), ::archive_entry_set_atime);
    deep_archive_set_entry_datetime(entry, e.get_creation_time(), ::archive_entry_set_birthtime);
    deep_archive_set_entry_datetime(entry, e.get_property_change_time(), ::archive_entry_set_ctime);
    deep_archive_set_entry_datetime(entry, e.get_modification_time(), ::archive_entry_set_mtime);

    ::archive_entry_set_uid(entry, e.get_user_id());
    ::archive_entry_set_gid(entry, e.get_group_id());

    return entry;
}

void deep_set_archive_error(const deep::core::result::stack &rs, struct ::archive *a)
{
    std::string str = "[";

    for(const auto &item : rs) {
        std::string str_args;

        for(auto &arg : item.get_argument_range()) {
            if(!str_args.empty())
                str_args += ", ";

            str_args += std::string("{") + arg.get_name() + " = " + arg.get_value() + "}";
        }

        if(!str.empty())
            str += ", ";

        str += std::to_string(item.get_value()) + " - " + item.get_message();
        if(!str_args.empty())
            str += ": " + str_args;
    }

    str += "]";

    ::archive_set_error(a, -1, "%s", str.data());
}

int deep_open_callback(struct ::archive *a, void *data)
{
    deep::core::result::stack rs;

    reinterpret_cast<deep::archive::io_device *>(data)->open(deep::archive::io_device::open_mode::write_only, rs);

    if(rs.has_failed()) {
        deep_set_archive_error(rs, a);
        return ARCHIVE_FATAL;
    }

    return ARCHIVE_OK;
}

auto deep_write_callback(struct ::archive *a, void *data, const void *buffer, std::size_t buffer_size)
{
    using result_type = deep::core::invoke_result_t<
                            ::archive_write_callback *,
                            struct ::archive *, void *, const void *, std::size_t
                        >;

    deep::core::result::stack rs;

    const std::size_t bytes_written = reinterpret_cast<deep::archive::io_device *>(data)->write(buffer, buffer_size, rs);

    if(rs.has_failed()) {
        deep_set_archive_error(rs, a);
        return result_type{-1};
    }

    return deep::core::adjust_integral<result_type>(bytes_written);
}

int deep_close_callback(struct ::archive *, void *data)
{
    reinterpret_cast<deep::archive::io_device *>(data)->close();
    return ARCHIVE_OK;
}

void deep_ensure_created_archive_ptr(struct ::archive *&ptr, deep::core::result::stack &rs)
{
    if(ptr == nullptr) {
        ptr = ::archive_write_new();

        if(ptr == nullptr)
            rs.assign(deep::archive::result_code::out_of_memory_t());
    }
}

void deep_delete_archive_ptr(struct ::archive *&ptr)
{
    if(ptr != nullptr) {
        ::archive_write_free(ptr);
        ptr = nullptr;
    }
}

}

struct DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN deep::archive::writer::data {
    bool is_open_;
    struct ::archive *ptr_;
    deep::archive::io_device *device_;
    deep::archive::entry_writer *current_entry_;
};

struct DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN deep::archive::entry_writer::data {
    deep::archive::writer *current_writer_;
};

deep::archive::writer::writer() noexcept
{
    this->impl_->ptr_ = nullptr;
    this->impl_->device_ = nullptr;
    this->impl_->is_open_ = false;
    this->impl_->current_entry_ = nullptr;
}

deep::archive::writer::writer(deep::archive::io_device &dev)
    : writer()
{
    this->impl_->device_ = &dev;
}

deep::archive::writer::writer(deep::archive::writer &&other) noexcept
    : writer()
{
    this->swap(other);
}

deep::archive::writer::~writer()
{
    if(this->impl_->ptr_ != nullptr) {
        deep::core::result::stack ignored_rs;

        this->finish(ignored_rs);
        deep_delete_archive_ptr(this->impl_->ptr_);
    }
}

void deep::archive::writer::set_format(deep::archive::format fmt, deep::core::result::stack &rs)
{
    int (*set_format_func)(struct ::archive *) = nullptr;

    switch(fmt) {
    case deep::archive::format::cpio:
        set_format_func = &::archive_write_set_format_cpio;
        break;

    case deep::archive::format::gnutar:
        set_format_func = &::archive_write_set_format_gnutar;
        break;

    case deep::archive::format::seven_zip:
        set_format_func = &::archive_write_set_format_7zip;
        break;

    case deep::archive::format::zip:
        set_format_func = &::archive_write_set_format_zip;
        break;
    }

    if(set_format_func == nullptr) {
        rs.assign(deep::archive::result_code::unsupported_format_t(), fmt);
        return;
    }

    deep_ensure_created_archive_ptr(this->impl_->ptr_, rs);

    if(rs.has_failed())
        return;

    deep::archive::detail::execute_archive_function(rs, set_format_func, this->impl_->ptr_);
}

void deep::archive::writer::add_filter(deep::archive::filter f, deep::core::result::stack &rs)
{
    int (*add_filter_func)(struct ::archive *) = nullptr;

    switch(f) {
    case deep::archive::filter::bzip2:
        add_filter_func = &::archive_write_add_filter_bzip2;
        break;

    case deep::archive::filter::compress:
        add_filter_func = &::archive_write_add_filter_compress;
        break;

    case deep::archive::filter::gzip:
        add_filter_func = &::archive_write_add_filter_gzip;
        break;

    case deep::archive::filter::lzma:
        add_filter_func = &::archive_write_add_filter_lzma;
        break;

    case deep::archive::filter::xz:
        add_filter_func = &::archive_write_add_filter_xz;
        break;
    }

    if(add_filter_func == nullptr) {
        rs.assign(deep::archive::result_code::unsupported_filter_t(), f);
        return;
    }

    deep_ensure_created_archive_ptr(this->impl_->ptr_, rs);

    if(rs.has_failed())
        return;

    deep::archive::detail::execute_archive_function(rs, add_filter_func, this->impl_->ptr_);
}

void deep::archive::writer::open(deep::core::result::stack &rs)
{
    if (!this->impl_->is_open_) {
        if(this->impl_->device_ == nullptr) {
            rs.assign(deep::archive::result_code::device_not_set_t());
            return;
        }

        deep::archive::detail::execute_archive_function(rs, &::archive_write_open, this->impl_->ptr_, this->impl_->device_, &deep_open_callback, &deep_write_callback, &deep_close_callback);

        if(rs.has_failed())
            return;

        this->impl_->is_open_ = true;
    }
}

deep::archive::entry_writer deep::archive::writer::add_entry(const deep::archive::entry &e, deep::core::result::stack &rs)
{
    deep_ensure_created_archive_ptr(this->impl_->ptr_, rs);

    if(rs.has_failed())
        return {};

    if(!this->impl_->is_open_) {
        rs.assign(deep::archive::result_code::archive_not_open_t());
        return {};
    }

    if(this->impl_->current_entry_ != nullptr) {
        rs.assign(deep::archive::result_code::entry_already_active_t());
        return {};
    }

    std::unique_ptr<::archive_entry, void(*)(::archive_entry*)> entry_ptr(construct_archive_entry(e, rs), ::archive_entry_free);

    if(rs.has_failed())
        return {};

    deep::archive::detail::execute_archive_function(rs, &::archive_write_header, this->impl_->ptr_, entry_ptr.get());

    if(rs.has_failed())
        return {};

    deep::archive::entry_writer entry_writer;

    this->impl_->current_entry_ = &entry_writer;
    entry_writer.impl_->current_writer_ = this;

    return entry_writer;
}

void deep::archive::writer::finish(deep::core::result::stack &rs)
{
    if(this->impl_->is_open_) {
        deep::archive::detail::execute_archive_function(rs, &::archive_write_close, this->impl_->ptr_);
        this->impl_->is_open_ = false;
    }

    if(this->impl_->current_entry_ != nullptr) {
        this->impl_->current_entry_->impl_->current_writer_ = nullptr;
        this->impl_->current_entry_ = nullptr;
    }
}

deep::archive::writer &deep::archive::writer::operator=(deep::archive::writer &&other) noexcept
{
    deep::archive::writer tmp(std::move(other));
    this->swap(tmp);
    return *this;
}

void deep::archive::writer::swap(deep::archive::writer &other) noexcept
{
    using std::swap;

    swap(this->impl_->ptr_, other.impl_->ptr_);
    swap(this->impl_->device_, other.impl_->device_);
    swap(this->impl_->is_open_, other.impl_->is_open_);
    swap(this->impl_->current_entry_, other.impl_->current_entry_);

    if(this->impl_->current_entry_ != nullptr)
        this->impl_->current_entry_->impl_->current_writer_ = this;

    if(other.impl_->current_entry_ != nullptr)
        other.impl_->current_entry_->impl_->current_writer_ = &other;
}

/*** entry_writer ***/
deep::archive::entry_writer::entry_writer() noexcept
{
    this->impl_->current_writer_ = nullptr;
}

deep::archive::entry_writer::entry_writer(deep::archive::entry_writer &&other) noexcept
    : entry_writer()
{
    this->swap(other);
}

deep::archive::entry_writer::~entry_writer()
{
    deep::core::result::stack ignored_rs;
    this->finish(ignored_rs);
}

void deep::archive::entry_writer::swap(deep::archive::entry_writer &other) noexcept
{
    using std::swap;

    swap(this->impl_->current_writer_, other.impl_->current_writer_);

    if(this->impl_->current_writer_ != nullptr)
        this->impl_->current_writer_->impl_->current_entry_ = this;

    if(other.impl_->current_writer_ != nullptr)
        other.impl_->current_writer_->impl_->current_entry_ = &other;
}

std::size_t deep::archive::entry_writer::write_data(const void *buffer, std::size_t buffer_size, deep::core::result::stack &rs)
{
    if(this->impl_->current_writer_ != nullptr && this->impl_->current_writer_->impl_->current_entry_ == this) {
        const auto bytes_written = ::archive_write_data(this->impl_->current_writer_->impl_->ptr_, buffer, buffer_size);

        if(bytes_written < 0) {
            rs = deep::archive::detail::translate_libarchive_error(this->impl_->current_writer_->impl_->ptr_, -1);
            return 0;
        }

        return deep::core::adjust_integral<std::size_t>(bytes_written);
    }

    rs.assign(deep::archive::result_code::inactive_entry_t());

    return 0;
}

void deep::archive::entry_writer::finish(deep::core::result::stack &rs)
{
    if(this->impl_->current_writer_ != nullptr && this->impl_->current_writer_->impl_->current_entry_ == this) {
        deep::archive::detail::execute_archive_function(rs, &::archive_write_finish_entry, this->impl_->current_writer_->impl_->ptr_);

        this->impl_->current_writer_->impl_->current_entry_ = nullptr;
        this->impl_->current_writer_ = nullptr;
    }
}

deep::archive::entry_writer &deep::archive::entry_writer::operator=(deep::archive::entry_writer &&other) noexcept
{
    deep::archive::entry_writer tmp(std::move(other));
    this->swap(tmp);
    return *this;
}
