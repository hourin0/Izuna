#include "izuna/record.hpp"
#include <izuna/index.hpp>

namespace izuna {

int Index::AddField(Field field) {
    // Conflict: there's already a field with that ID.
    if (fields.find(field.GetId()) == fields.end())
        return 1;

    field.SetOffset(offset);
    offset += field.Export().length();

    fields[field.GetId()] = field;
    return 0;
}

void Index::AddRecord(Record record) {
    record.SetOffset(offset);
    offset += record.Export().length();

    records.push_back(record);
}

}

