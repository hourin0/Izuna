#include <cstdio>

#include <izuna/date.hpp>
#include <izuna/enums.hpp>
#include <izuna/izuna.hpp>

int main(void) {
    // Example loading exporting and importing izuna::Date.
    izuna::Izuna table("testing_date", izuna::Mode::File);
    table.Init();
    table.Sync();

    const izuna::Field &busy = table.AddField(izuna::Field("busy", izuna::Type::Bool));

    // We're tracking which date we're busy, so date should be a primary key.
    const izuna::Field &date = table.AddField(
        izuna::Field("date", izuna::Type::Date), true
    );

    table.AddRecord(
        izuna::Record()
            .AddField(date, izuna::Date(2024, 8, 31))
            .AddField(busy, true)
    );

    table.AddRecord(
        izuna::Record()
            .AddField(date, izuna::Date(2023, 4, 30))
            .AddField(busy, true)
    );

    table.AddRecord(
        izuna::Record()
            .AddField(date, izuna::Date(2023, 3, 14))
            .AddField(busy, false)
    );

    for (const auto &days: table.Select()) {
        printf("%s: ", days->GetData(date)->ToString().c_str());
        if ((bool)days->GetData(busy).value() == true)
            printf("this is a busy day.\n");
        else
            printf("we're free this day.\n");
    }

    izuna::FilterOpt busyDays([&](const izuna::Record &record) {
        return (bool)record.GetData(busy).value();
    });

    printf("Busy days, sorted:\n");
    izuna::Vector busyDaysSorted = table.Sort(date).Filter(busyDays);
    // Do not do like this. Filter() removes elements, thus causing the iterator
    // to go all wrong. Instead, create an izuna::Vector like above.
    // for (const auto &days: table.Sort(date).Filter(busyDays)) {
    for (const auto &days: busyDaysSorted) {
        printf("%s.\n", days->GetData(date)->ToString().c_str());
    }

    // Demonstration of FindByPk().
    const izuna::Record &day = table.FindByPk(izuna::Date(2024, 8, 31));
    printf("%s: ", day.GetData(date)->ToString().c_str());
    if ((bool)day.GetData(busy).value() == true)
        printf("this is a busy day.\n");
    else
        printf("we're free this day.\n");

    table.Sync();
    return 0;
}

