#ifndef IZUNA_IZUNAC_H_
#define IZUNA_IZUNAC_H_ 1

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    IzunaModeRam,
    IzunaModeNormal,
    IzunaModeFile,
    IzunaModeSystem
} izuna_Mode_t;

typedef void* izuna_Izuna_t;
typedef void* izuna_Field_t;
typedef void* izuna_Record_t;
typedef void* izuna_Data_t;

izuna_Izuna_t izuna_NewIzuna(const char *name, izuna_Mode_t);
int izuna_InitIzuna(izuna_Izuna_t);

#ifdef __cplusplus
}
#endif

#endif

