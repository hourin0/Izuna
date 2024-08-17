#ifndef IZUNA_FIELD_DESCRIPTOR_HPP_
#define IZUNA_FIELD_DESCRIPTOR_HPP_ 1

#include <izuna/descriptor.hpp>

namespace izuna {

class FieldDescriptor : public Descriptor {
public:
    std::string ToIzunaDescriptor(void) const override;
    int FromIzunaDescriptor(const std::string&) override;

private:
};

}

#endif

