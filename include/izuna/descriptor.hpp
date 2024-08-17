#ifndef IZUNA_DESCRIPTOR_HPP_
#define IZUNA_DESCRIPTOR_HPP_ 1

#include <string>

namespace izuna {

class Descriptor {
public:
    virtual std::string ToIzunaDescriptor(void) const = 0;
    virtual int FromIzunaDescriptor(const std::string&) = 0;

    void SetId(size_t id) { this->id = id; }
    size_t GetId(void) const { return id; }

private:
    size_t id;
};

}

#endif

