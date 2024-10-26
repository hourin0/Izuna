#include <fstream>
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
    std::fstream &buffer = file.Write().value();
    buffer.seekp(0, std::ios::beg);

    // If I do fprintf() then it only writes until 0x00 is
    // encountered, which means the header is unfinished.
    std::string header = MakeHeader();
    for (size_t i=0; i<32; i++) // Header is always 32 bytes.
        file.Putc(header[i]);

    file.Print("[IZUNA:INDEX]\n");
    index.CalcOffset();

    file.Print("%s", index.Export().c_str());

    file.Print("[IZUNA:DATA]\n");
    for (const auto &[id, field]: index.GetFields())
        file.Print("%s\n", field.Export().c_str());

    // Record::Export() appends a newline character, we don't need
    // to print a newline here.
    for (const auto &[id, record]: index.GetRecords())
        file.Print("%s", record.Export().c_str());

    return SyncErr::Ok;
}

// Having the (void) functions calling these alternatives is fine,
// but I rather have those separeted, because they probably
// have different use cases, plus I don't want the alternative
// function to do anything with the file field of an Izuna instance.
SyncErr Izuna::SyncWrite(const std::string &path) {
    izuna::File mFile(path);
    std::fstream &buffer = mFile.Write().value();
    buffer.seekp(0, std::ios::beg);

    // If I do fprintf() then it only writes until 0x00 is
    // encountered, which means the header is unfinished.
    std::string header = MakeHeader();
    for (size_t i=0; i<32; i++) // Header is always 32 bytes.
        file.Print("%c", header[i]);

    file.Print("[IZUNA:INDEX]\n");
    index.CalcOffset();

    file.Print("%s", index.Export().c_str());

    file.Print("[IZUNA:DATA]\n");
    for (const auto &[id, field]: index.GetFields())
        file.Print("%s\n", field.Export().c_str());

    // Record::Export() appends a newline character, we don't need
    // to print a newline here.
    for (const auto &[id, record]: index.GetRecords())
        file.Print("%s", record.Export().c_str());

    return SyncErr::Ok;
}

SyncErr Izuna::SyncRead(const std::string &path) {
    File mFile(path);
    std::fstream &buffer = mFile.Read();
    buffer.seekg(0, std::ios::beg);

    uint32_t magic = 0;
    // 0 bytes read => file must be empty.
    if (buffer.read((char*)&magic, sizeof (uint32_t)))
        return SyncErr::Empty;

    // Signature mismatch.
    if (magic != IZUNA_MAGIC)
        return SyncErr::Mismatch;

    // Skipping the version identifier ("IZUNA\0XX.YY").
    buffer.seekg(11, std::ios::cur);

    // Getting primary key.
    if (buffer.read((char*)&primaryKey, sizeof (uint32_t)))
        return SyncErr::NoPk;

    // TODO: rewrite this in a better way.
    uint32_t skip = 32 + strlen("[IZUNA:INDEX]\n");
    buffer.seekg(skip, std::ios::cur);

    std::string line;

    while (std::getline(buffer, line, '\n')) {
        if (line == "[IZUNA:DATA]") break;
        index.Import(line);
    }

    // Get current position, should be right after [IZUNA:DATA], so
    // we can fseek() to get field and record data.
    skip = buffer.tellg();

    index.RequestParseFields(buffer, skip);
    index.RequestParseRecords(buffer, skip);

    return SyncErr::Ok;
}

SyncErr Izuna::SyncRead(void) {
    std::fstream &buffer = file.Read();
    buffer.seekg(0, std::ios::beg);

    uint32_t magic = 0;
    // 0 bytes read => file must be empty.
    if (!buffer.read((char*)&magic, sizeof (uint32_t)))
        return SyncErr::Empty;

    printf("%x\n", magic);

    // Signature mismatch.
    if (magic != IZUNA_MAGIC)
        return SyncErr::Mismatch;

    // Skipping the version identifier ("IZUNA\0XX.YY").
    buffer.seekg(11, std::ios::cur);

    // Getting primary key.
    if (!buffer.read((char*)&primaryKey, sizeof (uint32_t)))
        return SyncErr::NoPk;

    // TODO: rewrite this in a better way.
    uint32_t skip = 32 + strlen("[IZUNA:INDEX]\n");
    buffer.seekg(skip, std::ios::beg);
    printf("%d\n", (int)buffer.tellg());

    std::string line;

    while (std::getline(buffer, line, '\n')) {
        if (line == "[IZUNA:DATA]") break;
        printf("%s\n", line.c_str());
        index.Import(line);
    }

    // Get current position, should be right after [IZUNA:DATA], so
    // we can fseek() to get field and record data.
    skip = buffer.tellg();

    index.RequestParseFields(buffer, skip);
    index.RequestParseRecords(buffer, skip);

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

