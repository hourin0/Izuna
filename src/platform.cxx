#include <izuna/izuna.hpp>

#include <string>
#include <filesystem>

#include <izuna/enums.hpp>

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
            // TODO: implement for Windows, *nix.
            break;
    }

    path += ".izn";

    return path;
}

void Izuna::HandleDirs(void) {
    namespace fs = std::filesystem;

    switch (mode) {
        case Mode::Normal:
            if (!fs::exists(".izuna/"))
                fs::create_directory(".izuna/");

        case Mode::File:
            break;

        case Mode::System:
            // TODO: implement for Windows, *nix.
            break;

        case Mode::Ram:
            break;
    }
}

}
