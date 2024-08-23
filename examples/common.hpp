#ifndef IZUNA_EXAMPLE_COMMON_HPP_
#define IZUNA_EXAMPLE_COMMON_HPP_ 1

#include <string>

#include <izuna/izuna.hpp>

// Creating a table. Each Izuna instance is a table.
// Global variables are frowned upon, however this is
// only a demo.
izuna::Izuna students;

void PrintStudent(const izuna::Record *student) {
    // Retrieve data from a record.
    auto name = student->GetData(students.FindField("name"));
    auto age = student->GetData(students.FindField("age"));
    auto academy = student->GetData(students.FindField("academy"));

    // Abort if one of the data is empty.
    if (!name.has_value() ||
        !age.has_value() ||
        !academy.has_value())
        return;

    printf(
        "%s (age %s), studying at %s.\n",
        name->ToString().c_str(),
        age->ToString().c_str(),
        academy->ToString().c_str()
    );
}

void AddStudent(
    const std::string &name,
    int age,
    const std::string &academy
) {
    // Find and cache fields so I can add them faster.
    static const izuna::Field &fname = students.FindField("name");
    static const izuna::Field &fage = students.FindField("age");
    static const izuna::Field &facademy = students.FindField("academy");

    // Using izuna::Record::AddFields() is also fine, however
    // I'm using izuna::Record::AddField() here to demonstrate.
    students.AddRecord(
        izuna::Record()
            .AddField(fname, name)
            .AddField(fage, age)
            .AddField(facademy, academy)
    );
}
#endif

