#include <izuna/enums.hpp>
#include <izuna/field.hpp>
#include <izuna/izuna.hpp>

int main(void) {
    izuna::Izuna table;
    table.Init();

    const izuna::Field &id = table.AddField("id", izuna::Type::Integer, true);

    // This should throw exception as there should only be one primary key per table.
    // Uncomment this line and comment out the next line to test.
    // const izuna::Field &name = table.AddField("name", izuna::Type::String, true);
    const izuna::Field &name = table.AddField("name", izuna::Type::String, false);

    table.AddRecord(izuna::Record().AddField(id, 1));

    // This should throw exception as we're trying to add a record without
    // a primary key value.
    table.AddRecord(izuna::Record().AddField(name, std::string("test")));

    return 0;
}

