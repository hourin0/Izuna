#include "izuna/field.hpp"
#include <izuna/enums.hpp>
#include <izuna/izuna.hpp>

using izuna::Type;
using izuna::FieldErr;

izuna::Izuna *playlist;
izuna::Field fieldName, fieldAuthor, fieldYear;

void AddSong(
    const std::string &name,
    const std::string &author,
    int year
);

void PrintSong(const izuna::Record*);

int main(void) {
    playlist = new izuna::Izuna("playlist", izuna::Mode::File);
    playlist->Init();
    playlist->Sync();

    bool tableCreated = false;

    if (playlist->AddField(izuna::Field("name", Type::String)) ==
        FieldErr::Duplicate) {
        // If there's a duplicate field, we know for sure that the table is
        // created.
        tableCreated = true;
        printf("Field `name` already in record, not added.\n");
    }

    if (playlist->AddField(izuna::Field("author", Type::String)) ==
        FieldErr::Duplicate)
        printf("Field `author` already in record, not added.\n");

    if (playlist->AddField(izuna::Field("year", Type::Integer)) ==
        FieldErr::Duplicate)
        printf("Field `year` already in record, not added.\n");

    fieldName = playlist->FindField("name");
    fieldAuthor = playlist->FindField("author");
    fieldYear = playlist->FindField("year");

    // Adding records only if table is not created.
    if (!tableCreated) {
        AddSong("Bad", "Michael Jackson", 1987);
        AddSong("Invisible", "Duran Duran", 2021);
        AddSong("Snake Eater", "Cynthia Harrell", 2004);
        AddSong("Enter Sandman", "Metallica", 1991);
    }

    for (const auto &song: playlist->Select())
        PrintSong(song);

    playlist->Sync();
    delete playlist;
    return 0;
}

void AddSong(
    const std::string &name,
    const std::string &author,
    int year
) {
    playlist->AddRecord(
        izuna::Record()
            .AddField(fieldName, name)
            .AddField(fieldAuthor, author)
            .AddField(fieldYear, year)
    );
}

void PrintSong(const izuna::Record *song) {
    auto name = song->GetData(fieldName);
    auto author = song->GetData(fieldAuthor);
    auto year = song->GetData(fieldYear);

    if (!name.has_value() ||
        !author.has_value() ||
        !year.has_value())
        return;

    printf(
        "%s by %s (%s).\n",
        name->ToString().c_str(),
        author->ToString().c_str(),
        year->ToString().c_str()
    );
}


