#include "gtest/gtest.h"

#include "deep/archive/writer.hpp"
#include "deep/archive/io_device.hpp"
#include "deep/core/adjust_integral.hpp"

#include <iostream>
#include <vector>
#include <cstdint>
#include <unistd.h>
#include <fcntl.h>

namespace {

class device_error final : public deep::core::result::category
{
public:
    using unsupported_read_operation_t = deep::core::result::code<device_error, 1>;

    const char *get_name() const noexcept override {
        return "test-writer-vector-device";
    }

    const char *get_message(deep::core::result::severity, int value) const noexcept override {
        switch(value) {
        case device_error::unsupported_read_operation_t::get_value():
            return "Unsupported read operation (download xml)";
        }

        this->show_invalid_value_message_and_exit(value);
    }

    void create(deep::core::result::stack::item &, device_error::unsupported_read_operation_t) const {
    }

    static const device_error &instance() noexcept {
        static device_error cat;
        return cat;
    }
};

class vector_device final : public deep::archive::io_device
{
public:
    explicit vector_device(std::vector<std::uint8_t> &v) : vec_(v) {}

    void open(deep::archive::io_device::open_mode, deep::core::result::stack &) override {
        this->vec_.clear();
    }

    std::size_t read(void *, std::size_t, deep::core::result::stack &rs) override {
        rs.assign(device_error::unsupported_read_operation_t());
        return 0;
    }

    std::size_t write(const void *buffer, std::size_t buffer_size, deep::core::result::stack &) override {
        this->vec_.insert(this->vec_.end(), static_cast<const std::uint8_t *>(buffer), static_cast<const std::uint8_t *>(buffer) + buffer_size);
        return buffer_size;
    }

    void close() override {

    }

private:
    std::vector<std::uint8_t> &vec_;
};

}

TEST(WriterText, WriterZipFile) {
    static std::vector<std::string> fakefiles =
    {
        {"Ainda assim, existem dúvidas a respeito de como o aumento do diálogo entre os diferentes setores produtivos estimula a padronização das posturas dos órgãos dirigentes com relação às suas atribuições."},
        {"Podemos já vislumbrar o modo pelo qual o entendimento das metas propostas afeta positivamente a correta previsão do orçamento setorial."},
        {"No entanto, não podemos esquecer que o desafiador cenário globalizado apresenta tendências no sentido de aprovar a manutenção do investimento em reciclagem técnica."},
        {"O que temos que ter sempre em mente é que o fenômeno da Internet é uma das consequências da gestão inovadora da qual fazemos parte."},
        {"É claro que o fenômeno da Internet agrega valor ao estabelecimento dos índices pretendidos."},
        {"Nunca é demais lembrar o peso e o significado destes problemas, uma vez que a valorização de fatores subjetivos afeta positivamente a correta previsão do sistema de formação de quadros que corresponde às necessidades."},
        {"Assim mesmo, a consolidação das estruturas cumpre um papel essencial na formulação das posturas dos órgãos dirigentes com relação às suas atribuições."}
    };

    deep::core::result::stack rs;
    std::vector<uint8_t> compressedData;
    vector_device vectorDevice(compressedData);

    deep::archive::writer writer(vectorDevice);
    writer.set_format(deep::archive::format::gnutar, rs);

    EXPECT_FALSE(rs.has_failed());

    int seq = 1;
    for(auto fakefile : fakefiles) {
        deep::archive::entry e;
        e.set_name(std::to_string(seq) + ".file");
        e.set_size(fakefile.size());
        e.set_type(deep::archive::entry_type::regular_file);
        e.set_permissions(deep::archive::entry_permission::owner_read | deep::archive::entry_permission::owner_write |
                          deep::archive::entry_permission::group_read | deep::archive::entry_permission::others_read);

        deep::archive::entry_writer entry_writer = writer.add_entry(e, rs);

        EXPECT_FALSE(rs.has_failed());

        std::size_t bytes_written = 0;

        while(bytes_written < fakefile.size()) {
            bytes_written += entry_writer.write_data(fakefile.data() + bytes_written, fakefile.size() - bytes_written, rs);
            EXPECT_FALSE(rs.has_failed());

            if(rs.has_failed())
                break;
        }

        entry_writer.finish(rs);
        EXPECT_FALSE(rs.has_failed());
        seq++;
    }

    writer.finish(rs);
    EXPECT_FALSE(rs.has_failed());

    int fd = open("/tmp/compressed.tar.gz", O_WRONLY | O_CREAT, 0666);
    EXPECT_FALSE(fd < 0);

    ssize_t r = write(fd, reinterpret_cast<void *>(compressedData.data()), deep::core::adjust_integral<std::size_t>(compressedData.size()));
    close(fd);
    EXPECT_TRUE(r == deep::core::adjust_integral<ssize_t>(compressedData.size()));
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
