#include <cstdio>

#include <izuna/date.hpp>
#include <izuna/enums.hpp>
#include <izuna/izuna.hpp>

int main(void) {
    // Example loading exporting and importing izuna::Date.
    izuna::Izuna table("testing_date", izuna::Mode::File);
    table.Init();
    table.Sync();

    const izuna::Field &date = table.AddField(izuna::Field("date", izuna::Type::Date));

    table.AddRecord(izuna::Record().AddField(date, izuna::Date(2024, 8, 31)));
    table.AddRecord(izuna::Record().AddField(date, izuna::Date(2023, 4, 30)));
    table.AddRecord(izuna::Record().AddField(date, izuna::Date(2023, 3, 14)));

    for (const auto &dates: table.Select()) {
        printf("%s.\n", dates->GetData(date)->ToString().c_str());
    }

    table.Sync();
    return 0;
}

