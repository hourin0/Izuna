#include <izuna/izuna.hpp>

#include <cstdint>

#include <string>

uint32_t izuna::Hash(const std::string &str) {
    size_t i = 0;
    uint32_t hash = 0;
    size_t len = str.length();

    while (i != len) {
        hash += str[i++];
        hash += hash << 10;
        hash ^= hash >> 6;
    }

    hash += hash << 3;
    hash ^= hash >> 11;
    hash += hash << 15;

    return hash;
}

