#ifndef IZUNA_ENUMS_HPP_
#define IZUNA_ENUMS_HPP_ 1

#include <cstdint>

#include <string>

namespace izuna {

// Izuna mode for opening a database file.
enum class Mode : uint8_t {
    // In Mode::Ram, Izuna will not create directories and files,
    // everything is stored in RAM and will be deleted when program
    // exits.
    Ram,

    // In Mode::Normal, Izuna will create a directory called .izuna, and
    // put the database file there.
    Normal,

    // In Mode::File, .izuna directory will not be created, and the
    // database file is opened at current working directory.
    File,

    // In Mode::System, Izuna will create the database files inside your
    // config directory. $APPDATA$ on Windows, and ~/.config/izuna on *nix
    // (if ~/.config/izuna doesn't exist it will be created).
    // TODO: handle possible Izuna conflicts.
    System
};

// Errors when reading and parsing an IZN file.
enum class SyncErr : uint8_t {
    Ok = 0,
    Empty,  // Attempting to read an empty file.
            // This isn't really a fatal error.
    Mismatch,   // Izuna's 0x1216FFAA mismatch.
    NoPk,       // File doesn't contain primary key.
};

// Data type for fields.
struct Type {
    enum Enum : uint8_t {
        None,
        String,

        Real,
        Double = Real,
        Float = Real,

        Bool,
        Date,

        Integer
    };

    Type::Enum type;

    operator int(void) const { return type; }

    Type(Type::Enum type) : type(type) { }
    Type() = default;

    static std::string ToString(uint8_t);
    static Type::Enum FromString(const std::string&);
};

enum class FieldErr : uint8_t {
    Ok = 0,
    Duplicate,
    PrimaryDuplicate,
};

}

#endif

