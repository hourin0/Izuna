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
    Record(void) = default;

    std::string Export(void) const override;

    // Only parses the first line of the Record (ID and line count).
    // The rest is done by Izuna::ParseData().
    // This returns line count and reserves space for the map.
    int Import(const std::string&) override;

    // Returns reference to self to chain the functions.
    // If the Field already exists, it will be overwritten with
    // new data.
    // These functions throw std::invalid_argument if Field
    // and Data's data types do not match.
    Record &AddField(const Field&, Data);
    Record &AddFields(
        const std::vector<std::pair<const Field&, Data>>&
    );

    std::optional<Data> GetData(const Field&) const;

    // Get data and automatically unwraps for you.
    // As the S stands for "Sure", this function should
    // only be used when you're sure that the data exists.
    Data GetDataS(const Field&) const;

    // Get data, returns a default data value if
    // it doesn't exist. The D stands for "Default".
    Data GetDataD(const Field&) const;

    // Get data, returns the data argument if
    // it doesn't exist. The O stands for "Or".
    Data GetDataO(const Field&, Data) const;

private:
    // An array of Field ID - Field data pairs.
    std::unordered_map<uint32_t, Data> data;
};

}

#endif

