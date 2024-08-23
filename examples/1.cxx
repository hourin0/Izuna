#include <cstdio>

#include <izuna/izuna.hpp>

using std::string;

void PrintStudent(const izuna::Record &student);
void AddStudent(const string &name, int age, const string &academy);

// Creating a table. Each Izuna instance is a table.
// Global variables are frowned upon, however this is
// only a demo.
izuna::Izuna students;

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

void PrintStudent(const izuna::Record &student) {
    // Retrieve data from a record.
    auto name = student.GetData(students.FindField("name"));
    auto age = student.GetData(students.FindField("age"));
    auto academy = student.GetData(students.FindField("academy"));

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

void AddStudent(const std::string &name, int age, const string &academy) {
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

