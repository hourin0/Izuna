#include <izuna/file.hpp>

#include <cstdio>

#include <stdexcept>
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

    if (LockExists())
        Unlock();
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
    // TODO: should Write() be blocked if lock exists, or
    // should it throw?
    if (LockExists())
        throw std::runtime_error("File is currently locked.\n");

    if (currentMode != 1) {
        Close();
        file = fopen(name.c_str(), "wb");
    }

    MakeLock();

    return file;
}

const std::string &File::GetName(void) const {
    return name;
}

}

