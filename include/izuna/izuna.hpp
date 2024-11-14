#ifndef IZUNA_IZUNA_HPP_
#define IZUNA_IZUNA_HPP_ 1

#include <cstdint>
#include <cstdio>

#include <string>
#include <vector>
#include <optional>

#include "data.hpp"
#include "enums.hpp"
#include "field.hpp"
#include "file.hpp"
#include "filter.hpp"
#include "index.hpp"
#include "record.hpp"
#include "vector.hpp"

#define IZUNA_MAGIC 0x1216FFAA

#define IZUNA_VERSION_MAJOR 1
#define IZUNA_VERSION_MINOR 5

namespace izuna {

typedef std::reference_wrapper<const Record> RecordRef;

struct IzunaOpt {
    bool forceWrite;
    bool syncOnDestruction;

    Mode mode;
};

class Izuna {
public:
    // Izuna defaults to RAM mode.
    Izuna(void);
    Izuna(const std::string &name, Mode mode=Mode::Normal);
    ~Izuna(void);

    void ForceWrite(void);

    // Opens database file and check for appropriate permissions.
    // This also creates .izuna/ directory if it doesn't exist.
    // Private member `buffer` is guaranteed to be fopen()ed in
    // appropriate mode (writing if file doesn't exist, reading otherwise).
    // Returns ERRNO on error.
    int Init(void);

    // Syncs changes with file. Calls SyncWrite() and
    // SyncRead() depending on `bool writing`.
    // Private member `writing` is set to false if SyncRead() is called.
    // Returns enum izuna::SyncErr.
    SyncErr Sync(void);

    // Returns if this is the first time Izuna access the database file
    // (file doesn't exist before).
    bool DoesFileExist(void) const;

    SyncErr SyncWrite(const std::string &path);
    SyncErr SyncRead(const std::string &path);

    SyncErr SyncWrite(void);
    SyncErr SyncRead(void);

    // Writes the header section to a string. See SPECS.md.
    std::string MakeHeader(void);

    // Add a field and returns const reference to that field.
    // If there's another field with the same ID, it will be overwritten
    // by the new one.
    // This function throws std::invalid_argument if you are trying
    // to add a second primary key.
    const Field &AddField(Field, bool isPrimary=false);
    const Field &AddField(const std::string&, Type type, bool isPrimary=false);

    // Adds a record. If there's already an identical record
    // (hash value returns the same), it will be overwritten.
    // This function throws std::invalid_argument if the Record
    // you're trying to add doesn't contain a primary key and
    // there's already a primary key in the Izuna instance.
    void AddRecord(Record);

    // Throws std::out_of_range if field doesn't exist. Since
    // the programmer has total control of what field Izuna contains,
    // this is an exception.
    const Field &FindField(const std::string &name) const;

    // Returns 1 field found by primary key value. This function
    // will throw if:
    // - Data's Type doesn't match primary key's type.
    // - A primary key is not added.
    const Record &FindByPk(const Data&) const;

    // Alternative version that returns optional reference.
    std::optional<RecordRef> TryFindByPk(const Data&) const;

    // Returns the whole table. Similar to SQL's SELECT *.
    // This variation copies all records to a std::vector,
    // taking the most memory, but is the safest since no pointers
    // magics are involved.
    std::vector<Record> SelectWithCopy(
        const FilterOpt& = FilterOpt()
    ) const;

    // Non-copy variation.
    Vector Select(
        const FilterOpt& = FilterOpt()
    ) const;

    // Sort in ascending order based on Field, and the variation
    // that filters before sorting.
    Vector Sort(
        const Field&,
        const FilterOpt& = FilterOpt()
    ) const;

    // Removes all records which qualifies the filter.
    size_t Remove(const FilterOpt& = FilterOpt());

    // Replace data of records matching the filter with newData.
    void Update(const Field&, Data, const FilterOpt& = FilterOpt());

    // Used in case the user wants to extend Izuna.
    const Index &GetIndex(void) const;
    Index &GetIndexMut(void);

private:
    // Returns path to database file, considering mode.
    std::string GetPath(const std::string &name) const;
    void HandleDirs(void);

    bool force; // Force write to file.
    bool writing;
    Mode mode;

    uint32_t primaryKey;

    File file;

    Index index;

    // First time opening this Izuna database? (file doesn't exist).
    bool firstTime;
};

// Returns IZUNA_MAGIC.
uint32_t Check(void);

// Returns string of git revision.
const char *GitRevision(void);

// Jenkin's one-at-a-time hash. Better hash functions exist, but
// this one is just far more simple.
uint32_t Hash(const std::string&);

}

#endif

