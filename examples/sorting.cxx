#include <cstdio>

#include <algorithm>
#include <vector>

#include <izuna/izuna.hpp>

#include "common.hpp"

int main(void) {
    InitTable();

    const izuna::Field &age = students.FindField("age");

    printf("Sorting students by age (ascending):\n");
    for (const auto &student: students.Sort(age))
        PrintStudent(student);

    printf("\nSorting students by age (descending):\n");
    std::vector<const izuna::Record*> sorted = students.Sort(age);
    std::reverse(sorted.begin(), sorted.end());
    for (const auto &student: sorted)
        PrintStudent(student);

    return 0;
}

