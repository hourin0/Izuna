#ifndef IZUNA_INDEX_HPP_
#define IZUNA_INDEX_HPP_ 1

#include <cstddef>
#include <cstdint>

#include <unordered_map>
#include <vector>

#include <izuna/descriptor.hpp>
#include <izuna/field.hpp>
#include <izuna/record.hpp>

namespace izuna {

class Index : Descriptor {
public:
    Index(void);

    // Return 0 if success. Returns 1 if there's
    // already a field with that name.
    int AddField(Field);

    // Records should always be valid. All the
    // checkings should be done when creating the
    // Record.
    void AddRecord(Record);

    std::string Export(void) const override;
    int Import(const std::string&) override;

    const std::unordered_map<uint32_t, Field> GetFields(void) const;
    const std::vector<Record> &GetRecords(void) const;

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

