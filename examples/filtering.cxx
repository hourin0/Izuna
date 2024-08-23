#include <cstdio>

#include <izuna/izuna.hpp>

#include "common.hpp"

int main(void) {
    // Initialize the table, and emptying stuff.
    students.Init();

    // No need to call izuna::Izuna::Sync(), because this Izuna
    // instance uses Mode::Ram.

    // Adding some fields.
    students.AddField(izuna::Field("name", izuna::Type::String));
    students.AddField(izuna::Field("age", izuna::Type::Integer));
    students.AddField(izuna::Field("academy", izuna::Type::String));

    // Adding records.
    AddStudent("Onikata Kayoko", 18, "Gehenna");
    AddStudent("Rikuhachima Aru", 16, "Gehenna");
    AddStudent("Asagi Mutsuki", 16, "Gehenna");
    AddStudent("Asumi Toki", 16, "Millenium");

    // Izuna's filtering works by passing a izuna::FilterOpt
    // (which contains a lambda function) to SelectWithCopy().

    izuna::FilterOpt aboveLegalAge(
        [](const izuna::Record &record) {
            const izuna::Field &fage = students.FindField("age");
            return (int)record.GetData(fage).value() >= 18;
        }
    );

    for (const auto &student: students.SelectWithCopy(aboveLegalAge))
        PrintStudent(student);

    return 0;
}

