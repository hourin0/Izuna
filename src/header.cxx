#include <izuna/izuna.hpp>

#include <cstdio>
#include <cstring>

#include <string>

std::string izuna::Izuna::MakeHeader(void) {
    std::string header{};

    // IZUNA_MAGIC.
    // Don't ask.
    uint32_t magic = IZUNA_MAGIC;
    header.append(reinterpret_cast<const char*>(&magic), sizeof (magic));

    // Identifier.
    header += "IZUNA";
    header += '\0'; // std::string doesn't append the NULL character
                    // if I put it in the "IZUNA" above.

    // Version.
    char version[10];
    snprintf(
        version,
        10,
        "%02d.%02d",
        IZUNA_VERSION_MAJOR,
        IZUNA_VERSION_MINOR
    );
    header += version;

    // Primary key.
    uint32_t primary = primaryKey;
    header.append(reinterpret_cast<const char*>(&primary), sizeof (primary));

    // Padding.
    header.resize(32, '\0');

    return header;
}

