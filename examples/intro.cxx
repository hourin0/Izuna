#include <cstdio>

#include <izuna/izuna.hpp>

#include "common.hpp"

int main(void) {
    printf(
        "Running Izuna version %02d.%02d (%s).\n",
        IZUNA_VERSION_MAJOR,
        IZUNA_VERSION_MINOR,
        izuna::GitRevision()
    );

    InitTable();

    // Print all records in the table.

    for (auto student: students.Select())   // This is similar to SQL's SELECT *.
        PrintStudent(student);

    return 0;
}

