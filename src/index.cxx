#include "izuna/record.hpp"
#include <izuna/index.hpp>

namespace izuna {

int Index::AddField(Field field) {
    // Conflict: there's already a field with that ID.
    if (fields.find(field.GetId()) == fields.end())
        return 1;

    fields[field.GetId()] = field;
    offset += field.Export().length();
    return 0;
}

void Index::AddRecord(Record record) {
    records.push_back(record);
    offset += record.Export().length();
}

}

