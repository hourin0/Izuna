#ifndef IZUNA_FIELD_HPP_
#define IZUNA_FIELD_HPP_ 1

#include <string>

#include <izuna/descriptor.hpp>
#include <izuna/enums.hpp>

namespace izuna {

class Field : public Descriptor {
public:
    Field(const std::string &name);
    Field(const std::string &name, Type);
    Field(void) = default;

    Type GetType(void) const;
    void SetType(Type);

    std::string Export(void) const override;
    int Import(const std::string&) override;

    void Debug(void) const;

private:
    Type type;
};

}

#endif

