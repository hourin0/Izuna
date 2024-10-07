#include <izuna/izunac.h>

int main(void) {
    izuna_Izuna_t izuna = izuna_NewIzuna("helloworld", IzunaModeFile);
    izuna_CloseIzuna(izuna);
    return 0;
}

