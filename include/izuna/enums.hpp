#ifndef IZUNA_ENUMS_HPP_
#define IZUNA_ENUMS_HPP_ 1

#include <cstdint>

#include <string>

namespace izuna {

// Errors when reading and parsing an IZN file.
enum class SyncErr : uint8_t {
    Ok = 0,
    Empty,  // Attempting to read an empty file.
            // This isn't really a fatal error.
    Mismatch,   // Izuna's 0x1216FFAA mismatch.
};

// Data type for fields.
enum class Type : uint8_t {
    String,
    Float,
    Integer
};
std::string ToString(Type);

enum class FieldErr : uint8_t {
    Ok = 0,
    Duplicate,
    PrimaryDuplicate,
};

}

#endif

