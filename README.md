# Izuna
Izuna is a lightweight and flexible database manager library written in C++. Designed for
people who want a lightweight database manager without any external programs or libraries.
Izuna offers a native C++ API, making it easy to integrate into your projects.

Izuna **IS NOT** SQL, or a C++ library/interface of any existing DBMS, but an
entirely different database manager written from scratch.

## Features
- Compiled with `-Wall -Wextra -Werror -pedantic` for extra reliability.
- Custom file format: Izuna uses a custom file format to minimize read/write by only
needing to read the Index section first.
- Written in C++, providing a native API to seamlessly integrate with applications.
- Lambda-based querying: say goodbyte to SQL `WHERE` statements. Izuna provides
`izuna::FilterOpt` for intuitive and more powerful filtering of records.
- Thread safety.

## Examples
Below is a program to add songs to an Izuna table, then print songs written before 2000:
```Cpp
#include <izuna/izuna.hpp>

void AddSong(const std::string &name, const std::string &artist, int year);
void PrintSong(const izuna::Record*);

izuna::Izuna songs;

izuna::Field fieldName, fieldArtist, fieldYear;

int main(void) {
    songs.Init();

    fieldName = songs.AddField(izuna::Field("name", izuna::Type::String));
    fieldArtist = songs.AddField(izuna::Field("author", izuna::Type::String));
    fieldYear = songs.AddField(izuna::Field("year", izuna::Type::Integer));

    izuna::FilterOpt filter([](const izuna::Record &record){
        const auto &year = record.GetData(fieldYear);
        if (!year.has_value())
            return false;
        if ((int)year.value() <= 2000)
            return true;
        return false;
    });

    AddSong("Bad", "Michael Jackson", 1987);
    AddSong("Invisible", "Duran Duran", 2021);
    AddSong("Snake Eater", "Cynthia Harrell", 2004);
    AddSong("Enter Sandman", "Metallica", 1991);

    for (const auto &song: songs.Select(filter))
        PrintSong(song);

    return 0;
}

void PrintSong(const izuna::Record *song) {
    auto name = song->GetData(fieldName);
    auto artist = song->GetData(fieldArtist);
    auto year = song->GetData(fieldYear);

    if (!name.has_value() ||
        !artist.has_value() ||
        !year.has_value())
        return;

    printf(
        "%s by %s, written in %s.\n",
        name->ToString().c_str(),
        artist->ToString().c_str(),
        year->ToString().c_str()
    );
}

void AddSong(
    const std::string &name,
    const std::string &artist,
    int year
) {
    songs.AddRecord(
        izuna::Record()
            .AddField(fieldName, name)
            .AddField(fieldArtist, artist)
            .AddField(fieldYear, year)
    );
}
```
For other examples with comments and documentations, check examples/.

## Installation
### Using Izuna in other projects
Izuna provides a CMakeLists.txt, you can add Izuna as a Git submodule, and use CMake's
`add_subdirectory()` command to include it in your project.

### Building a library and install it to the system
Clone the Izuna repository, then use CMake to build:
```bash
git clone https://codeberg.org/hourin/Izuna
cd Izuna/
cmake -Bbuild ./ && cmake --build build/
```

## CMake options
- `ENABLE_LTO`: set this to `ON` to enable LTO (link-time optimization) for
  Izuna.
- `ENABLE_ASAN`: set this to `ON` to enable AddressSanatizer for detecting
  memory errors.
- `BUILD_EXAMPLES`: set this to `ON` build example programs included.
- `STANDARD_COMPLIANT`: set this to `OFF` to disable non-standard compliant
  optimization flags such as `-Ofast` and `-march=native`
- `OPTIMIZE_SPACE`: set this to `ON` to use the `-Oz` flag (aggressively
  optimize for space rather than speed, according to the GCC docs). Note that
  this overrides other optimizing options.

## Planned features
- A C wrapper.
- Optional lazy evaluation to optimize performance by loading data only when needed.
