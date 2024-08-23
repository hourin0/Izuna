#include <cstdio>

#include <izuna/izuna.hpp>

#include "common.hpp"

int main(void) {
    InitTable();

    // Izuna's filtering works by passing a izuna::FilterOpt
    // (which contains a lambda function) to SelectWithCopy().

    izuna::FilterOpt aboveLegalAge(
        [](const izuna::Record &record) {
            const izuna::Field &fage = students.FindField("age");
            return (int)record.GetData(fage).value() >= 18;
        }
    );

    for (const auto &student: students.Select(aboveLegalAge))
        PrintStudent(student);

    return 0;
}

