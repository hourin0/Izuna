#include <cstdio>

#include <izuna/izuna.hpp>
#include <izuna/vector.hpp>

#include "common.hpp"

int main(void) {
    InitTable();

    izuna::FilterOpt below18(
        [](const izuna::Record &record) {
            const izuna::Field &fage = students.FindField("age");
            return (int)record.GetData(fage).value() < 18;
        }
    );

    izuna::FilterOpt studyingAtGehenna(
        [](const izuna::Record &record) {
            const izuna::Field &facademy = students.FindField("academy");
            std::string academy = record.GetData(facademy).value();
            return academy == "Gehenna";
        }
    );

    // Demonstrates chained filtering by using izuna::Vector.
    izuna::Vector select = students
        .Select()
        .Filter(below18)
        .Filter(studyingAtGehenna);

    for (const auto &student: select)
        PrintStudent(student);

    return 0;
}

