#ifndef IZUNA_RECORD_HPP_
#define IZUNA_RECORD_HPP_ 1

#include <cstddef>

#include <string>

namespace izuna {

class Record {
public:
    std::string ToIzunaDescriptor(void) const;
    int FromIzunaDescriptor(const std::string&);

private:
    size_t id;
};

}

#endif

