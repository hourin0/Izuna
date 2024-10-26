#include <izuna/file.hpp>

#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>

#include <fstream>
#include <optional>
#include <stdexcept>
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
    if (currentMode == -1)
        file.seekg(offset, std::ios::beg);
    else if (currentMode == 1)
        file.seekp(offset, std::ios::beg);
}

void File::SeekCurrent(size_t offset) {
    if (currentMode == -1)
        file.seekg(offset, std::ios::cur);
    else if (currentMode == 1)
        file.seekp(offset, std::ios::cur);
}

void File::Putc(int ch) {
    if (currentMode != 1)
        throw std::invalid_argument("File " + name
            + " is not opened in write mode");
    file << (char)ch;
}

size_t File::Print(const char *fmt, ...) {
    if (currentMode != 1)
        throw std::invalid_argument("File " + name
            + " is not opened in write mode");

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

