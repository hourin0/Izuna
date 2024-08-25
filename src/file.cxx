#include <izuna/file.hpp>

#include <cstdio>

#include <string>

namespace izuna {

File::File(const std::string &path) {
    name = path;
}

File::~File(void) {
    Flush();
    Close();
    name.clear();
}

void File::Flush(void) {
    if (currentMode != 0)
        fflush(file);
}

void File::Close(void) {
    if (currentMode != 0)
        fclose(file);
}

FILE *File::Read(void) {
    if (currentMode != -1) {
        Flush();
        Close();
        file = fopen(name.c_str(), "rb");
    }

    return file;
}

FILE *File::Write(void) {
    if (currentMode != 1) {
        Close();
        file = fopen(name.c_str(), "wb");
    }

    return file;
}

void File::MakeLock(void) {
    ;
}

void File::Unlock(void) {
    ;
}

bool File::LockExists(void) const {
    return true;
}

}

