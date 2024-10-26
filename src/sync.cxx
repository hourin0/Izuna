#include <izuna/izuna.hpp>

#include <cstdio>
#include <cstring>
#include <cstdint>

#include <izuna/file.hpp>
#include <izuna/enums.hpp>

#if !defined(getline) && !defined(_GNU_SOURCE)
static int getline(char **lineptr, size_t *n, FILE *stream) {
    static char line[256];
    char *ptr;
    unsigned int len;

    if (lineptr == NULL || n == NULL) {
        errno = EINVAL;
        return -1;
    }

     if (ferror(stream))
            return -1;

     if (feof(stream))
            return -1;

     fgets(line,256,stream);

     ptr = strchr(line,'\n');
     if (ptr)
            *ptr = '\0';

     len = strlen(line);

     if ((len+1) < 256)
     {
            ptr = (char*)realloc(*lineptr, 256);
            if (ptr == NULL)
                 return(-1);
            *lineptr = ptr;
            *n = 256;
     }

     strcpy(*lineptr,line);
     return(len);
}
#endif

namespace izuna {

SyncErr Izuna::SyncWrite(void) {
    FILE *buffer = file.Write();
    fseek(buffer, 0, SEEK_SET);

    // If I do fprintf() then it only writes until 0x00 is
    // encountered, which means the header is unfinished.
    std::string header = MakeHeader();
    for (size_t i=0; i<32; i++) // Header is always 32 bytes.
        fputc(header[i], buffer);

    fprintf(buffer, "[IZUNA:INDEX]\n");
    index.CalcOffset();

    fprintf(buffer, "%s", index.Export().c_str());

    fprintf(buffer, "[IZUNA:DATA]\n");
    for (const auto &[id, field]: index.GetFields())
        fprintf(buffer, "%s\n", field.Export().c_str());

    // Record::Export() appends a newline character, we don't need
    // to print a newline here.
    for (const auto &[id, record]: index.GetRecords())
        fprintf(buffer, "%s", record.Export().c_str());

    return SyncErr::Ok;
}

// Having the (void) functions calling these alternatives is fine,
// but I rather have those separeted, because they probably
// have different use cases, plus I don't want the alternative
// function to do anything with the file field of an Izuna instance.
SyncErr Izuna::SyncWrite(const std::string &path) {
    izuna::File mFile(path);
    FILE *buffer = mFile.Write();
    fseek(buffer, 0, SEEK_SET);

    std::string header = MakeHeader();
    for (size_t i=0; i<32; i++)
        fputc(header[i], buffer);

    fprintf(buffer, "[IZUNA:INDEX]\n");
    index.CalcOffset();

    fprintf(buffer, "%s", index.Export().c_str());

    fprintf(buffer, "[IZUNA:DATA]\n");
    for (const auto &[id, field]: index.GetFields())
        fprintf(buffer, "%s\n", field.Export().c_str());

    for (const auto &[id, record]: index.GetRecords())
        fprintf(buffer, "%s", record.Export().c_str());

    return SyncErr::Ok;
}

SyncErr Izuna::SyncRead(const std::string &path) {
    File mFile(path);
    FILE *buffer = mFile.Read();
    fseek(buffer, 0, SEEK_SET);

    uint32_t magic = 0;
    if (fread(&magic, sizeof (uint32_t), 1, buffer) == 0)
        return SyncErr::Empty;

    if (magic != IZUNA_MAGIC)
        return SyncErr::Mismatch;

    fseek(buffer, 11, SEEK_CUR);

    if (fread(&primaryKey, sizeof (uint32_t), 1, buffer) == 0)
        return SyncErr::NoPk;

    uint32_t skip = 32 + strlen("[IZUNA:INDEX]");
    fseek(buffer, skip, SEEK_SET);

    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, buffer) != -1) {
        if (strcmp(line, "[IZUNA:DATA]\n") == 0) break;
        index.Import(line);
    }

    skip = ftell(buffer);

    index.RequestParseFields(buffer, skip);
    index.RequestParseRecords(buffer, skip);

    if (line != nullptr)
        free(line);

    return SyncErr::Ok;
}

SyncErr Izuna::SyncRead(void) {
    FILE *buffer = file.Read();
    fseek(buffer, 0, SEEK_SET);

    uint32_t magic = 0;
    // 0 bytes read => file must be empty.
    if (fread(&magic, sizeof (uint32_t), 1, buffer) == 0)
        return SyncErr::Empty;

    // Signature mismatch.
    if (magic != IZUNA_MAGIC)
        return SyncErr::Mismatch;

    // Skipping the version identifier ("IZUNA\0XX.YY").
    fseek(buffer, 11, SEEK_CUR);

    // Getting primary key.
    if (fread(&primaryKey, sizeof (uint32_t), 1, buffer) == 0)
        return SyncErr::NoPk;

    // TODO: rewrite this in a better way.
    uint32_t skip = 32 + strlen("[IZUNA:INDEX]");
    fseek(buffer, skip, SEEK_SET);

    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, buffer) != -1) {
        if (strcmp(line, "[IZUNA:DATA]\n") == 0) break;
        index.Import(line);
    }

    // Get current position, should be right after [IZUNA:DATA], so
    // we can fseek() to get field and record data.
    skip = ftell(buffer);

    index.RequestParseFields(buffer, skip);
    index.RequestParseRecords(buffer, skip);

    if (line != nullptr)
        free(line);

    return SyncErr::Ok;
}

SyncErr Izuna::Sync(void) {
    // Refuse writing if using RAM mode.
    if (mode == Mode::Ram)
        return SyncErr::Ok;

    if (writing) {
        return SyncWrite();
    }
    else {
        writing = true;
        return SyncRead();
    }
}

}

