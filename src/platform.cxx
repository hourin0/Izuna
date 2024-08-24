#include <izuna/izuna.hpp>

#include <cstdlib>

#include <string>
#include <filesystem>

#include <izuna/enums.hpp>

#if defined(__linux__)
#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>
#endif

namespace fs = std::filesystem;

static std::string GetSysConfigPath(void) {
    std::string path{};

#if defined(__linux__)
    struct passwd *pw = getpwuid(getuid());
    path = std::string(pw->pw_dir) + "/.config/izuna/";
#endif

    return path;
}

namespace izuna {

std::string Izuna::GetPath(const std::string &name) const {
    std::string path{};

    switch (mode) {
        case Mode::Ram:
            break;

        case Mode::Normal:
            path = ".izuna/" + name;
            break;

        case Mode::File:
            path = name;
            break;

        case Mode::System:
            path = GetSysConfigPath() + name;
            break;
    }

    path += ".izn";

    return path;
}

void Izuna::HandleDirs(void) {
    switch (mode) {
        case Mode::Normal:
            if (!fs::exists(".izuna/"))
                fs::create_directory(".izuna/");

        case Mode::File:
            break;

        case Mode::System:
        {
            std::string dir = GetSysConfigPath();
            if (!fs::exists(dir))
                fs::create_directory(dir);
            break;
        }

        case Mode::Ram:
            break;
    }
}

}
