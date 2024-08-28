# Migrating from SQL to Izuna
Unfortunately there's no way to convert a SQL database into an Izuna file,
but here are some common SQL commands and their Izuna equivalents.

## Creating a table
```SQL
CREATE TABLE songs (
    name varchar(255),
    artist varchar(255),
    year int
);
```
Izuna equivalent:
```Cpp
izuna::Izuna songs;
songs.AddField(izuna::Field("name", izuna::Type::String));
songs.AddField(izuna::Field("artist", izuna::Type::String));
songs.AddField(izuna::Field("year", izuna::Type::Integer));
```

## Inserting a field
```SQL
INSERT INTO songs (name, artist, year)
VALUES ('Enter Sandman', 'Metallica', 1991);
```
Izuna equivalent:
```Cpp
const izuna::Field &name = songs.FindField("name");
const izuna::Field &artist = songs.FindField("artist");
const izuna::Field &year = songs.FindField("year");

songs.AddRecord(
    izuna::Record()
        .AddField(name, std::string("Enter Sandman"))
        .AddField(artist, std::string("Metallica"))
        .AddField(year, 1991)
);
```

## Selecting all fields
```SQL
SELECT * FROM songs;
```
Izuna equivalent:
```Cpp
auto selectResult = songs.Select();
```

## Selecting specific fields
```SQL
SELECT name FROM songs;
```
There's no Izuna equivalents for this command.

## Selecting with condition
```SQL
SELECT * FROM songs
WHERE year < 2000
```
Izuna equivalent:
```Cpp
izuna::FilterOpt filter([](const izuna::Record &record){
    const auto &year = record.GetData(year);
    if (!year.has_value())
        return false;
    if ((int)year.value() <= 2000)
        return true;
    return false;
});

auto songsBefore2000 = songs.Select(filter);
```
Izuna doesn't need `AND`, `OR`, `NOT`, and `LIKE`. The lambda expression
can do even more than that.

## Sorting records
```SQL
SELECT * FROM songs
ORDER BY year ASC;
```
Izuna equivalent:
```Cpp
auto sortedByYear = songs.Sort(year);
```
For sorting in descending order, use `std::reverse`.

## Deleting records
```SQL
DELETE FROM songs
WHERE year < 2000;
```
Izuna equivalent:
```Cpp
// filter is declared above.
songs.Delete(filter);
```

```SQL
DELETE FROM songs;
```
In Izuna:
```Cpp
songs.Delete();
```

## Updating records
```SQL
UPDATE songs
SET name = 'Hello World'
WHERE year < 2000
```
Izuna equivalent:
```Cpp
// name and filter is declared above.
songs.Update(name, std::string("Hello World"), filter);
```

