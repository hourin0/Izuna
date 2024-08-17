#ifndef IZUNA_RECORD_HPP_
#define IZUNA_RECORD_HPP_ 1

#include <izuna/descriptor.hpp>

namespace izuna {

class Record : public Descriptor {
public:
    std::string ToIzunaDescriptor(void) const override;
    int FromIzunaDescriptor(const std::string&) override;

private:
};

}

#endif

