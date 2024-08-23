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
    index.CalcOffset();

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

    // Get current position, should be right after [IZUNA:DATA], so
    // we can fseek() to get field and record data.
    skip = ftell(buffer);

    for (auto &field: index.GetFieldsMut()) {
        printf("Offset %lu\n", field.second.GetOffset());
        fseek(buffer, skip + field.second.GetOffset(), SEEK_SET);

        getline(&line, &len, buffer);

        for (size_t i=0; i<strlen(line); i++)
            printf("%02x ", line[i]);
        putchar('\n');

        printf("Field ID %u: %s", (uint32_t)field.first, line);
        field.second.Import(line);
    }

    for (auto &field: index.GetFieldsMut()) {
        printf("2nd: Field %lu, %s.\n", field.second.GetId(), ToString(field.second.GetType()).c_str());
    }

    if (line != nullptr)
        free(line);

    return SyncErr::Ok;
}

SyncErr Izuna::Sync(void) {
    // Refuse writing if using RAM mode.
    if (mode == Mode::Ram)
        return SyncErr::Ok;

    if (writing)
        return SyncWrite();
    else {
        writing = true;
        return SyncRead();
    }
}

}

