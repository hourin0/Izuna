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

    // Print all records in the table.
    for (auto student: students.SelectWithCopy())   // This is similar to SQL's SELECT *.
        PrintStudent(student);

    return 0;
}

