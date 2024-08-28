// Demonstrates izuna::Update() with filter option.
// This code replaces the academy name of all students who is
// 16 years old to "Trinity".

#include <cstdio>

#include <izuna/filter.hpp>
#include <izuna/izuna.hpp>

#include "common.hpp"

int main(void) {
    InitTable();

    const auto &fage = students.FindField("age");
    izuna::FilterOpt filter(
        [&](const izuna::Record &record) {
            return (int)record.GetData(fage).value() == 16;
        }
    );

    const auto &facademy = students.FindField("academy");
    students.Update(facademy, std::string("Trinity"), filter);

    for (auto student: students.Select())
        PrintStudent(student);

    return 0;
}

