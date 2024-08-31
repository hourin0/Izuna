#ifndef IZUNA_INDEX_HPP_
#define IZUNA_INDEX_HPP_ 1

#include <cstddef>
#include <cstdint>

#include <mutex>
#include <map>

#include <izuna/descriptor.hpp>
#include <izuna/enums.hpp>
#include <izuna/field.hpp>
#include <izuna/filter.hpp>
#include <izuna/record.hpp>

namespace izuna {

class Index : Descriptor {
public:
    Index(void);

    // Duplicate fields are overwritten (if you add a Field,
    // and the field hash map happens to contain a Field of that ID,
    // it will be overwritten by the new one).
    const Field &AddField(Field, size_t id);

    // Records should always be valid. All the
    // checkings should be done when creating the
    // Record.
    void AddRecord(Record, size_t id);

    std::string Export(void) const override;

    // Parse 1 LINE from [IZUNA:INDEX].
    int Import(const std::string&) override;

    // Parse fields and records from FILE.
    // These function do not perform the initial fseek(),
    // so it's up to izuna::Izuna::SyncRead() to jump
    // to the correct position before calling.
    void RequestParseFields(FILE*, size_t skip);
    void RequestParseRecords(FILE*, size_t skip);

    const Field &GetField(size_t id) const;

    // Get fields map.
    const std::unordered_map<uint32_t, Field> &GetFields(void) const;

    // Get records vector.
    const std::map<uint32_t, Record> &GetRecords(void) const;

    // Removes records matching the filter. Returns number
    // of records removed.
    size_t RemoveRecords(const FilterOpt&);

    // Replace data of fields of records matching the filter with newData.
    void UpdateRecords(const Field &target, Data newData, const FilterOpt&);

    // Because fields are stored in a std::unordered_map,
    // their order is not guaranteed, which means offset
    // values calculated when adding fields may be incorrect.
    // This function calculates and sets field offsets based
    // on the order of the fields as they are stored in the map.
    void CalcOffset(void);

    // Parse data from string, also sets ID in the id argument.
    Data ParseData(const std::string&, size_t *id) const;

    // Parse a record, taking into account primary keys.
    // When a primary key is added, the hash of the string value of
    // the record's primary key field is returned.
    // Default behavior when primary key is not added is hashing
    // the exported string of the record.
    uint32_t Hash(const Record&, size_t primaryKey) const;

private:
    // TODO: write a test to see if this works.
    std::mutex index;

    // Hash map for fields and records. First key is the ID,
    // second one is the data.
    // TODO: figure out if Descriptor::id is necessary.
    std::unordered_map<uint32_t, Field> fields;

    // std::unordered_map is faster than std::map, I know.
    // However when I use std::unordered_map, the order of
    // the records is changed every time Sync() is called.
    // This isn't really a bug, since offset values are
    // still calculated correctly, thus all the records still
    // have their appropriate data values, but it's quite
    // irritating to see records changing place everytime.
    std::map<uint32_t, Record> records;

    // Current byte offset from the start of data
    // section.
    size_t offset;
};

}

#endif

