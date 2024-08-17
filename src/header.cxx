#include <izuna/izuna.hpp>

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

    header += std::to_string(IZUNA_VERSION_MAJOR);
    header += ".";
    header += std::to_string(IZUNA_VERSION_MINOR);

    // Padding.
    header.resize(32, '\0');

    return header;
}

