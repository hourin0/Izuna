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

typedef enum {
    IzunaSyncOk,
    IzunaSyncEmpty,
    IzunaSyncMismatch,
    IzunaNoPk
} izuna_SyncErr_t;

typedef enum {
    IzunaDataNone,
    IzunaDataString,
    IzunaDataReal,
    IzunaDataDouble = IzunaDataReal,
    IzunaDataFloat = IzunaDataReal,
    IzunaDataBool,
    IzunaDataDate,
    IzunaDataInteger
} izuna_DataType_t;

typedef enum {
    IzunaFieldOk,
    IzunaFieldDuplicate,
    IzunaFieldPrimaryDuplicate
} izuna_FieldErr_t;

typedef void* izuna_Izuna_t;
typedef void* izuna_Field_t;
typedef void* izuna_Record_t;
typedef void* izuna_Data_t;

izuna_Izuna_t izuna_NewIzuna(const char *name, izuna_Mode_t);
int izuna_InitIzuna(izuna_Izuna_t);
izuna_SyncErr_t izuna_Sync(izuna_Izuna_t);
izuna_SyncErr_t izuna_SyncWrite(izuna_Izuna_t, const char*);
izuna_SyncErr_t izuna_SyncRead(izuna_Izuna_t, const char*);
void izuna_CloseIzuna(izuna_Izuna_t);

#ifdef __cplusplus
}
#endif

#endif

