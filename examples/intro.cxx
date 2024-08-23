#include <cstdio>

#include <izuna/izuna.hpp>

#include "common.hpp"

int main(void) {
    InitTable();

    // Print all records in the table.

    for (auto student: students.Select())   // This is similar to SQL's SELECT *.
        PrintStudent(student);

    return 0;
}

