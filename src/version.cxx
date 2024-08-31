#include <izuna/izuna.hpp>

#include <cstdint>

uint32_t izuna::Check(void) {
    return IZUNA_MAGIC;
}

const char *izuna::GitRevision(void) {
#ifdef IZUNA_GIT_REV
    return IZUNA_GIT_REV;
#else
    return "(null)";
#endif
}

