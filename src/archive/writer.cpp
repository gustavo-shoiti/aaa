#include "deep/archive/writer.hpp"
#include "deep/archive/error.hpp"
#include "deep/archive/io_device.hpp"
#include "deep/archive/detail/helper.hpp"

#include "deep/core/adjust_integral.hpp"
#include "deep/core/show_message_and_exit.hpp"

#include <archive.h>
#include <archive_entry.h>

#include <memory>
#include <ctime>

namespace {

void set_entry_type(archive_entry * entry,
                    deep::archive::entry_type type,
                    deep::core::result::status &rs)
{
    if(type == deep::archive::entry_type::directory) {
        ::archive_entry_set_filetype(entry, AE_IFDIR);
    } else if(type == deep::archive::entry_type::regular_file) {
        ::archive_entry_set_filetype(entry, AE_IFREG);
    } else {
        rs = deep::archive::error_code::create_entry_type_invalid();
        return;
    }
}

void set_entry_permissions(archive_entry * entry,
                           const deep::core::flags<deep::archive::entry_permission> &permissions,
                           deep::core::result::status &)
{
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

    ::archive_entry_set_perm(entry, m);
}

std::time_t deep_archive_datetime_decode(const deep::core::datetime &datetime, long &nano_seconds)
{
    const long long int ms_epoch = datetime.to_msecs_since_epoch();
    nano_seconds = (ms_epoch % 1000) * 1000000;

    return ms_epoch / 1000;
}

void set_entry_datetime(archive_entry * entry, const deep::core::datetime datetime, std::function<void(archive_entry *, std::time_t, long)> set_date)
{
    long nano_seconds = 0;
    std::time_t seconds = deep_archive_datetime_decode(datetime, nano_seconds);

    set_date(entry, seconds, nano_seconds);
}

archive_entry * construct_archive_entry(const deep::archive::entry &e, deep::core::result::status &rs)
{
    archive_entry * entry = ::archive_entry_new();
    if(entry == nullptr) {
        rs = deep::archive::error_code::create_entry_allocating_error();
        return nullptr;
    }

    ::archive_entry_set_pathname(entry, e.get_name().data());
    ::archive_entry_set_size(entry, deep::core::adjust_integral<long long>(e.get_size()));

    set_entry_type(entry, e.get_type(), rs);
    if(rs.has_failed())
        return nullptr;

    set_entry_permissions(entry, e.get_permissions(), rs);
    if(rs.has_failed())
        return nullptr;

    set_entry_datetime(entry, e.get_access_time(), ::archive_entry_set_atime);
    set_entry_datetime(entry, e.get_creation_time(), ::archive_entry_set_birthtime);
    set_entry_datetime(entry, e.get_property_change_time(), ::archive_entry_set_ctime);
    set_entry_datetime(entry, e.get_modification_time(), ::archive_entry_set_mtime);

    ::archive_entry_set_uid(entry, e.get_user_id());
    ::archive_entry_set_gid(entry, e.get_group_id());

    return entry;
}

void deep_set_archive_error(const deep::core::result::status &rs, struct ::archive *a)
{
    std::string str = "[";

    for(decltype(auto) item : rs.get_item_range()) {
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

int deep_open_callback(struct archive *a, void *data)
{
    auto dev = reinterpret_cast<deep::archive::io_device *>(data);
    deep::core::result::status rs;

    dev->open(deep::archive::io_device::open_mode::write_only, rs);

    if(rs.has_failed()) {
        deep_set_archive_error(rs, a);
        return ARCHIVE_FATAL;
    }

    return ARCHIVE_OK;
}

ssize_t deep_write_callback(struct archive *a, void *data, const void *buffer, std::size_t buffer_size)
{
    auto dev = reinterpret_cast<deep::archive::io_device *>(data);
    deep::core::result::status rs;

    const std::size_t bytes_written = dev->write(buffer, buffer_size, rs);

    if(rs.has_failed()) {
        deep_set_archive_error(rs, a);
        return -1;
    }

    return deep::core::adjust_integral<ssize_t>(bytes_written);
}

int deep_close_callback(struct archive *, void *data)
{
    reinterpret_cast<deep::archive::io_device *>(data)->close();
    return ARCHIVE_OK;
}

}

struct DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN deep::archive::writer::data
{
    bool is_open_;
    struct ::archive * ptr_;
    deep::archive::io_device * device_;
    deep::archive::entry_writer::data * current_entry_writer_;

    /* Deveria ter sido implementado com um construtor recebendo um ponteiro para io_device, */
    /* porém como há um bug no std::is_constructible do GCC-5.4.0, este está retornando false, */
    /* impossibilitando a construção do deep::core::pimpl::container<data> do writer. */
    /* Assim foi optado por um construtor interno padrão, porém com a atribuição direta */
    /* da referência do io_device para o ponteiro 'device_' desta classe */
    data();
    data(data &&) = delete;
    data(const data &) = delete;
    ~data();

    void swap(data &) noexcept;

    data &operator=(data &&) = delete;
    data &operator=(const data &) = delete;
};

struct DEEPBASE_ARCHIVE_VISIBILITY_HIDDEN deep::archive::entry_writer::data
{
    deep::archive::writer::data *writer_data_;

    explicit data(deep::archive::writer::data *wd);
    data(data &&other) = delete;
    data(const data &) = delete;
    ~data();

    void swap(data &) noexcept;

    data &operator=(data &&) = delete;
    data &operator=(const data &) = delete;
};

deep::archive::writer::writer(deep::archive::io_device &dev)
{
    /* Veja o comentário em writer::data */
    this->impl_->device_ = &dev;
}

deep::archive::writer::~writer() = default;

void deep::archive::writer::set_format(deep::archive::format fmt, deep::core::result::status &rs)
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
        rs = deep::archive::error_code::create_unsupported_format(fmt);
        return;
    }

    deep::archive::detail::execute_archive_function(rs, set_format_func, this->impl_->ptr_);
}

void deep::archive::writer::add_filter(deep::archive::filter f, deep::core::result::status &rs)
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
        rs = deep::archive::error_code::create_unsupported_filter(f);
        return;
    }

    deep::archive::detail::execute_archive_function(rs, add_filter_func, this->impl_->ptr_);
}

deep::archive::entry_writer deep::archive::writer::add_entry(const deep::archive::entry &e, deep::core::result::status &rs)
{
    if(!this->impl_->is_open_) {
        deep::archive::detail::execute_archive_function(rs, &::archive_write_open, this->impl_->ptr_, this->impl_->device_, &deep_open_callback, &deep_write_callback, &deep_close_callback);

        if(rs.has_failed())
            return deep::archive::entry_writer(deep::archive::entry_writer::data(&*this->impl_));

        this->impl_->is_open_ = true;
    }

    if(this->impl_->current_entry_writer_ != nullptr) {
        rs = deep::archive::error_code::create_entry_already_active();
        return deep::archive::entry_writer(deep::archive::entry_writer::data(&*this->impl_));
    }

    std::unique_ptr<archive_entry, void(*)(archive_entry*)> entry(construct_archive_entry(e, rs), ::archive_entry_free);
    if(rs.has_failed())
        return deep::archive::entry_writer(deep::archive::entry_writer::data(&*this->impl_));

    deep::archive::detail::execute_archive_function(rs, &::archive_write_header, this->impl_->ptr_, entry.get());

    if(rs.has_failed())
        return deep::archive::entry_writer(deep::archive::entry_writer::data(&*this->impl_));

    return deep::archive::entry_writer(deep::archive::entry_writer::data(&*this->impl_));
}

void deep::archive::writer::finish(deep::core::result::status &rs)
{
    deep::archive::detail::execute_archive_function(rs, &::archive_write_close, this->impl_->ptr_);
}

void deep::archive::writer::swap(deep::archive::writer &other) noexcept
{
    this->impl_->swap(*other.impl_);
}

deep::archive::entry_writer::entry_writer(deep::archive::entry_writer &&other) noexcept
    : impl_(deep::core::in_place_t{}, other.impl_->writer_data_)
{
    other.impl_->writer_data_ = nullptr;
}

deep::archive::entry_writer::~entry_writer()
{
    deep::core::result::status ignored_rs;
    this->finish(ignored_rs);
}

void deep::archive::entry_writer::swap(deep::archive::entry_writer &other) noexcept
{
    this->impl_->swap(*other.impl_);
}

std::size_t deep::archive::entry_writer::write_data(const void *buffer, std::size_t buffer_size, deep::core::result::status &rs)
{
    if(this->impl_->writer_data_ != nullptr && this->impl_->writer_data_->current_entry_writer_ == &*this->impl_) {
        const ssize_t bytes_written = ::archive_write_data(this->impl_->writer_data_->ptr_, buffer, buffer_size);

        if(bytes_written < 0) {
            rs = deep::archive::detail::translate_libarchive_error(this->impl_->writer_data_->ptr_, -1);
            return 0;
        }

        return deep::core::adjust_integral<std::size_t>(bytes_written);
    }

    rs = deep::archive::error_code::create_inactive_entry();

    return 0;
}

void deep::archive::entry_writer::finish(deep::core::result::status &rs)
{
    if(this->impl_->writer_data_ != nullptr && this->impl_->writer_data_->current_entry_writer_ == &*this->impl_) {
        deep::archive::detail::execute_archive_function(rs, &::archive_write_finish_entry, this->impl_->writer_data_->ptr_);
        this->impl_->writer_data_->current_entry_writer_ = nullptr;
        this->impl_->writer_data_ = nullptr;
    }
}

deep::archive::entry_writer::entry_writer(deep::archive::entry_writer::data &&d)
    : impl_(deep::core::in_place_t{}, d.writer_data_)
{
    d.writer_data_ = nullptr;
}

/*** writer data ***/
deep::archive::writer::data::data()
    : is_open_(false),
      ptr_(::archive_write_new()),
      current_entry_writer_(nullptr)
{
    if(this->ptr_ == nullptr) {
        deep::core::show_message_and_exit("Não foi possível construir um 'archive'", 1);
    }
}

deep::archive::writer::data::~data()
{
    ::archive_write_free(this->ptr_);
    this->ptr_ = nullptr;
}

void deep::archive::writer::data::swap(deep::archive::writer::data &other) noexcept
{
    using std::swap;
    swap(this->is_open_, other.is_open_);
    swap(this->ptr_, other.ptr_);
    swap(this->device_, other.device_);
    swap(this->current_entry_writer_, other.current_entry_writer_);
}

/*** entry_writer data ***/
deep::archive::entry_writer::data::data(deep::archive::writer::data *wd)
    : writer_data_(wd)
{
    if(this->writer_data_ == nullptr) {
        deep::core::show_message_and_exit("Objeto 'writer' inválido", 1);
    }

    this->writer_data_->current_entry_writer_ = this;
}

deep::archive::entry_writer::data::~data()
{
    if(this->writer_data_ != nullptr && this->writer_data_->current_entry_writer_ == this)
        this->writer_data_->current_entry_writer_ = nullptr;
}

void deep::archive::entry_writer::data::swap(deep::archive::entry_writer::data &other) noexcept
{
    using std::swap;
    swap(this->writer_data_, other.writer_data_);
}
