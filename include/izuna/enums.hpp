#ifndef IZUNA_ENUMS_HPP_
#define IZUNA_ENUMS_HPP_ 1

#include <cstdint>

namespace izuna {

enum class Read : uint8_t {
    Empty = 1,  // Attempting to read an empty file.
    Mismatch,   // Izuna's 0x1216FFAA mismatch.
};

}

#endif

