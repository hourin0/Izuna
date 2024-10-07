#include "izuna/enums.hpp"
#include <izuna/izunac.h>

#include <izuna/izuna.hpp>

static izuna::Mode _IzunaModeFromCMode(izuna_Mode_t mode) {
    switch (mode) {
    case IzunaModeRam:
        return izuna::Mode::Ram;
    case IzunaModeFile:
        return izuna::Mode::File;
    case IzunaModeNormal:
        return izuna::Mode::Normal;
    case IzunaModeSystem:
        return izuna::Mode::System;
    default:
        return izuna::Mode::Ram;
    }
}

izuna_Izuna_t izuna_NewIzuna(const char *name, izuna_Mode_t mode) {
    izuna::Izuna *izuna = new izuna::Izuna(name, _IzunaModeFromCMode(mode));
    return izuna;
}

void izuna_CloseIzuna(izuna_Izuna_t arg) {
    delete static_cast<izuna::Izuna*>(arg);
}

int izuna_InitIzuna(izuna_Izuna_t izuna) {
    return static_cast<izuna::Izuna*>(izuna)->Init();
}

