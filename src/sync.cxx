#include <izuna/izuna.hpp>

#include <cstdio>
#include <cstring>

#include <izuna/enums.hpp>

namespace izuna {

SyncErr Izuna::SyncWrite(void) {
    fseek(buffer, 0, SEEK_SET);

    // If I do fprintf() then it only writes until 0x00 is
    // encountered, which means the header is unfinished.
    std::string header = MakeHeader();
    for (size_t i=0; i<32; i++) // Header is always 32 bytes.
        fputc(header[i], buffer);

    fprintf(buffer, "[IZUNA:INDEX]\n");
    fprintf(buffer, "%s", index.Export().c_str());

    fprintf(buffer, "[IZUNA:DATA]\n");
    for (auto field: index.GetFields())
        fprintf(buffer, "%s\n", field.second.Export().c_str());

    for (auto record: index.GetRecords())
        fprintf(buffer, "%s\n", record.Export().c_str());

    fflush(buffer);
    return SyncErr::Ok;
}

SyncErr Izuna::SyncRead(void) {
    fseek(buffer, 0, SEEK_SET);

    uint32_t magic = 0;
    // 0 bytes read => file must be empty.
    if (fread(&magic, sizeof (uint32_t), 1, buffer) == 0)
        return SyncErr::Empty;

    // Signature mismatch.
    if (magic != IZUNA_MAGIC)
        return SyncErr::Mismatch;

    // TODO: rewrite this in a better way.
    uint32_t skip = 32 + strlen("[IZUNA:INDEX]");
    fseek(buffer, skip, SEEK_SET);

    char *line = NULL;
    size_t len = 0;
    while (getline(&line, &len, buffer) != -1) {
        if (strcmp(line, "[IZUNA:DATA]\n") == 0) break;
        index.Import(line);
    }
    if (line != nullptr)
        free(line);

    skip += strlen("[IZUNA:DATA]");
    fseek(buffer, skip, SEEK_CUR);

    // TODO: parse all fields, but don't parse records just yet.

    return SyncErr::Ok;
}

SyncErr Izuna::Sync(void) {
    if (writing)
        return SyncWrite();
    else {
        writing = true;
        return SyncRead();
    }
}

}

