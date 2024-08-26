#ifndef IZUNA_INDEX_HPP_
#define IZUNA_INDEX_HPP_ 1

#include <cstddef>
#include <cstdint>

#include <unordered_map>
#include <vector>

#include <izuna/descriptor.hpp>
#include <izuna/enums.hpp>
#include <izuna/field.hpp>
#include <izuna/filter.hpp>
#include <izuna/record.hpp>

namespace izuna {

class Index : Descriptor {
public:
    Index(void);

    FieldErr AddField(Field);

    // Records should always be valid. All the
    // checkings should be done when creating the
    // Record.
    void AddRecord(Record);

    std::string Export(void) const override;

    // Parse 1 LINE from [IZUNA:INDEX].
    int Import(const std::string&) override;

    const Field &GetField(size_t id) const;

    // Get fields map. Immutable and mutable variations.
    const std::unordered_map<uint32_t, Field> &GetFields(void) const;
    std::unordered_map<uint32_t, Field> &GetFieldsMut(void);

    // Get records vector. Immutable and mutable variations.
    const std::vector<Record> &GetRecords(void) const;
    std::vector<Record> &GetRecordsMut(void);

    // Removes records matching the filter. Returns number
    // of records removed.
    size_t RemoveRecords(const FilterOpt&);

    // Because fields are stored in a std::unordered_map,
    // their order is not guaranteed, which means offset
    // values calculated when adding fields may be incorrect.
    // This function calculates and sets field offsets based
    // on the order of the fields as they are stored in the map.
    void CalcOffset(void);

private:
    // Hash map for fields. First key is the ID,
    // second one is the Field data.
    // TODO: figure out if Descriptor::id is
    // necessary.
    std::unordered_map<uint32_t, Field> fields;

    // Records doesn't have anything unique, so I
    // can't Hash a record. Thus, storing it in
    // a vector sounds like the best choice.
    std::vector<Record> records;

    // Current byte offset from the start of data
    // section.
    size_t offset;
};

}

#endif

