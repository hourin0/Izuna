#ifndef IZUNA_IZUNA_HPP_
#define IZUNA_IZUNA_HPP_ 1

#include <cstdint>

#define IZUNA_MAGIC 0x1216FFAA

#define IZUNA_VERSION_MAJOR 0
#define IZUNA_VERSION_MINOR 1

namespace izuna {

class Izuna {
public:

private:
};

// Returns IZUNA_MAGIC.
uint32_t Check(void);

}

#endif

