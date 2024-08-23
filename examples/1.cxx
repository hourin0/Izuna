#include <cstdio>

#include <izuna/izuna.hpp>

using std::string;

void PrintStudent(const izuna::Record &student);
void AddStudent(const string &name, int age, const string &academy);

izuna::Izuna students;

int main(void) {
    students.Init();

    students.AddField(izuna::Field("name", izuna::Type::String));
    students.AddField(izuna::Field("age", izuna::Type::Integer));
    students.AddField(izuna::Field("academy", izuna::Type::String));

    AddStudent("Onikata Kayoko", 18, "Gehenna");
    AddStudent("Rikuhachima Aru", 16, "Gehenna");
    AddStudent("Asagi Mutsuki", 16, "Gehenna");
    AddStudent("Asumi Toki", 16, "Millenium");

    for (auto student: students.SelectWithCopy())
        PrintStudent(student);

    return 0;
}

void PrintStudent(const izuna::Record &student) {
    auto name = student.GetData(students.FindField("name"));
    auto age = student.GetData(students.FindField("age"));
    auto academy = student.GetData(students.FindField("academy"));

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
    static const izuna::Field &fname = students.FindField("name");
    static const izuna::Field &fage = students.FindField("age");
    static const izuna::Field &facademy = students.FindField("academy");

    students.AddRecord(
        izuna::Record()
            .AddField(fname, name)
            .AddField(fage, age)
            .AddField(facademy, academy)
    );
}

