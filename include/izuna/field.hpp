#ifndef IZUNA_FIELD_HPP_
#define IZUNA_FIELD_HPP_ 1

#include <string>

#include <izuna/descriptor.hpp>
#include <izuna/enums.hpp>

namespace izuna {

class Field : public Descriptor {
public:
    Field(const std::string &name, Type = Type::None);
    Field(void) = default;

    Type GetType(void) const;
    void SetType(Type);

    const std::string &GetName(void) const;

    std::string Export(void) const override;
    int Import(const std::string&) override;

private:
    // Field name isn't really important, it's only
    // for the hash value, and to make debugging easier.
    std::string name;
    Type type;
};

}

#endif

