#include <izuna/izuna.hpp>

void AddSong(const std::string &name, const std::string &artist, int year);
void PrintSong(const izuna::Record*);

izuna::Izuna songs;

izuna::Field fieldName, fieldArtist, fieldYear;

int main(void) {
    songs.Init();

    songs.AddField(izuna::Field("name", izuna::Type::String));
    songs.AddField(izuna::Field("artist", izuna::Type::String));
    songs.AddField(izuna::Field("year", izuna::Type::Integer));

    fieldName = songs.FindField("name");
    fieldArtist = songs.FindField("artist");
    fieldYear = songs.FindField("year");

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

