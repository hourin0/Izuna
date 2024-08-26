#include <cstdio>

#include <izuna/izuna.hpp>

#include "common.hpp"
#include "izuna/field.hpp"
#include "izuna/filter.hpp"

int main(void) {
    InitTable();

    printf(
        "List of students before removing everyone who isn't a Gehenna student:\n"
    );
    for (auto student: students.Select())
        PrintStudent(student);

    izuna::FilterOpt notGehenna(
        [&](const izuna::Record &record) {
            const izuna::Field &academy = students.FindField("academy");
            return record.GetData(academy)->ToString() != "Gehenna";
        }
    );

    students.Remove(notGehenna);

    printf("List of students after removing:\n");
    for (auto student: students.Select())
        PrintStudent(student);

    return 0;
}

