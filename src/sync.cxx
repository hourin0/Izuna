#include <izuna/izuna.hpp>

#include <cstdio>

#include <izuna/enums.hpp>

namespace izuna {

int Izuna::SyncWrite(void) {
    fseek(buffer, 0, SEEK_SET);

    fprintf(buffer, "%s", MakeHeader().c_str());

    fflush(buffer);
    return 0;
}

int Izuna::SyncRead(void) {
    fseek(buffer, 0, SEEK_SET);

    uint32_t magic = 0;
    // 0 bytes read => file must be empty.
    if (fread(&magic, sizeof (uint32_t), 1, buffer) == 0)
        return (int)Read::Empty;

    // Signature mismatch.
    if (magic != IZUNA_MAGIC)
        return (int)Read::Mismatch;

    return 0;
}

int Izuna::Sync(void) {
    if (writing)
        return SyncWrite();
    else {
        writing = true;
        return SyncRead();
    }
}

}

