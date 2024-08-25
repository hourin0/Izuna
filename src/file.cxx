#include <izuna/file.hpp>

#include <cstdio>

#include <stdexcept>
#include <string>

namespace izuna {

File::File(const std::string &path) :
    currentMode(0),
    name(path),
    file(nullptr),
    lock(nullptr)
{ }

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
    if (currentMode == 0)
        return;

    fclose(file);
    file = NULL;

    if (LockExists())
        Unlock();

    currentMode = 0;
}

FILE *File::Read(void) {
    if (currentMode != -1) {
        Flush();
        Close();
        file = fopen(name.c_str(), "rb");
    }

    currentMode = -1;

    return file;
}

FILE *File::Write(void) {
    // TODO: should Write() be blocked if lock exists, or
    // should it throw?
    if (LockExistsPid())
        throw std::runtime_error("File is currently locked.\n");

    if (currentMode != 1) {
        Close();
        file = fopen(name.c_str(), "wb");
        MakeLock();
        currentMode = 1;
    }

    return file;
}

const std::string &File::GetName(void) const {
    return name;
}

}

