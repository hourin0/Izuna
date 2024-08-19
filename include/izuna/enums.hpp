#ifndef IZUNA_ENUMS_HPP_
#define IZUNA_ENUMS_HPP_ 1

#include <cstdint>

#include <string>

namespace izuna {

// Errors when reading and parsing an IZN file.
enum class Read : uint8_t {
    Empty = 1,  // Attempting to read an empty file.
    Mismatch,   // Izuna's 0x1216FFAA mismatch.
};

// Data type for fields.
enum class Type : uint8_t {
    String,
    Float,
    Integer
};

std::string ToString(Type);

}

#endif

