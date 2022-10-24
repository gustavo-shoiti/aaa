#include "deep/launcher/initialization.hpp"

#include "deep/cryptography/pkcs12.hpp"
#include "deep/cryptography/oid.hpp"

#include <iostream>
#include <fcntl.h>
#include <unistd.h>

int main()
{
    const char pfx_file_path[] = "/path/to/file.pfx";
    std::string pfx_password = "pass";

    deep::core::result::stack rs;
    deep::launcher::global_initialize(rs);
    if (rs.has_failed())
        return 1;

    auto fd = open(pfx_file_path, 0);
    if (fd == -1) {
        std::cerr << "Falha ao abrir arquivo: " << errno << std::endl;
        return 2;
    }

    char data[204800]{};
    auto size = read(fd, data, sizeof (data));
    if (size == -1) {
        std::cerr << "Falha ao ler arquivo: " << errno << std::endl;
        return 3;
    }

    deep::core::byte_array ba(data, data + size);
    auto pkcs12 = deep::cryptography::pkcs12::from_byte_array(ba, pfx_password, rs);
    if (rs.has_failed()) {
        std::cerr << rs.get_message() << std::endl;
        return 4;
    }

    std::cout << "Organization Name: " << pkcs12.get_certificate().find_first_oid(deep::cryptography::oid_organization_name) << std::endl;

    for (const auto &oid : pkcs12.get_certificate().find_oid(deep::cryptography::oid_organization_unit_name)) {
        std::cout << "Organization Unit Name: " << oid << std::endl;
    }

    deep::launcher::global_finalize();

    return 0;
}
