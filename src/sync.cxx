#include <izuna/izuna.hpp>

#include <cstdio>

namespace izuna {

int Izuna::SyncWrite(void) {
    fflush(buffer);
    return 0;
}

int Izuna::SyncRead(void) {
    return 0;
}

int Izuna::Sync(void) {
    if (writing)
        return SyncWrite();
    else {
        writing = false;
        return SyncRead();
    }
}

}

