#include <izuna/file.hpp>

#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>

#include <fstream>
#include <optional>
#include <string>

namespace izuna {

File::File(const std::string &path) :
    currentMode(0),
    name(path),
    file(nullptr),
    lock(nullptr) { }

File::~File(void) {
    Flush();
    Close();
    name.clear();
}

void File::Flush(void) {
    if (currentMode != 0)
        file.flush();
}

void File::Close(void) {
    if (currentMode == 0)
        return;

    file.close();

    if (LockExists())
        Unlock();

    currentMode = 0;
}

std::fstream &File::Read(void) {
    if (currentMode != -1) {
        Flush();
        Close();
        file = std::fstream(name, std::ios::in | std::ios::binary);
    }

    currentMode = -1;

    return file;
}

std::optional<std::reference_wrapper<std::fstream>> File::Write(void) {
    if (LockExistsPid())
        return std::nullopt;

    if (currentMode != 1) {
        Close();
        file = std::fstream(name.c_str(), std::ios::out | std::ios::binary);
        MakeLock();
        currentMode = 1;
    }

    return file;
}

void File::SeekBegin(size_t offset) {
    file.seekp(offset, std::ios::beg);
}

void File::SeekCurrent(size_t offset) {
    file.seekp(offset, std::ios::cur);
}

size_t File::Print(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    char buffer[BUFSIZ];
    vsprintf(buffer, fmt, args);
    file << buffer;

    va_end(args);
    return strlen(buffer);
}

const std::string &File::GetName(void) const {
    return name;
}

}

