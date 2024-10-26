#include <izuna/file.hpp>

#include <cstdio>

#include <fstream>
#include <functional>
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

const std::string &File::GetName(void) const {
    return name;
}

}

