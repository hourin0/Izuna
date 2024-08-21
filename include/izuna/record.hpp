#ifndef IZUNA_RECORD_HPP_
#define IZUNA_RECORD_HPP_ 1

#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

#include <izuna/descriptor.hpp>
#include <izuna/data.hpp>
#include <izuna/field.hpp>

namespace izuna {

class Record : public Descriptor {
public:
    // Construct Record with some data.
    Record(const std::vector<std::pair<const Field&, Data>>&);
    Record(void);

    std::string Export(void) const override;

    // Import() doesn't do anything. Importing a Record requires
    // getting a Field's data type, which Record doesn't have access
    // to. See izuna::Izuna::ParseData() in src/izuna.cxx.
    int Import(const std::string&) override;

    // Returns reference to self to chain the functions.
    // These functions throw std::invalid_argument if Field
    // and Data's data types do not match.
    Record &AddField(const Field&, Data);
    Record &AddFields(
        const std::vector<std::pair<const Field&, Data>>&
    );

    std::optional<Data> GetData(const Field&) const;

private:
    // An array of Field ID - Field data pairs.
    std::unordered_map<uint32_t, Data> data;
};

}

#endif

