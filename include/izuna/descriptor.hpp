#ifndef IZUNA_DESCRIPTOR_HPP_
#define IZUNA_DESCRIPTOR_HPP_ 1

#include <string>

namespace izuna {

class Descriptor {
public:
    virtual std::string Export(void) const = 0;
    virtual int Import(const std::string&) = 0;

    virtual ~Descriptor(void) = default;

    void SetId(size_t id) { this->id = id; }
    size_t GetId(void) const { return id; }

    void SetOffset(size_t offset) { this->offset = offset; }
    size_t GetOffset(void) const { return offset; }

private:
    size_t offset;
    size_t id;
};

}

#endif

