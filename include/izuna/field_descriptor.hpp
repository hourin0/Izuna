#ifndef IZUNA_FIELD_DESCRIPTOR_HPP_
#define IZUNA_FIELD_DESCRIPTOR_HPP_ 1

#include <cstddef>

#include <string>

namespace izuna {

class FieldDescriptor {
public:
    std::string ToIzunaDescriptor(void) const;
    int FromIzunaDescriptor(const std::string&);

private:
    size_t id;
};

}

#endif

