#include <izuna/izuna.hpp>

#include <cstdio>
#include <cstring>

#include <izuna/enums.hpp>

namespace izuna {

SyncErr Izuna::SyncWrite(void) {
    FILE *buffer = file.Read();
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

    // Record::Export() appends a newline character, we don't need
    // to print a newline here.
    for (auto record: index.GetRecords())
        fprintf(buffer, "%s", record.Export().c_str());

    fflush(buffer);
    return SyncErr::Ok;
}

SyncErr Izuna::SyncRead(void) {
    FILE *buffer = file.Write();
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
        fseek(buffer, skip + field.second.GetOffset(), SEEK_SET);
        getline(&line, &len, buffer);
        field.second.Import(line);
    }

    const auto &fields = index.GetFields();
    for (auto &record: index.GetRecordsMut()) {
        fseek(buffer, skip + record.GetOffset(), SEEK_SET);
        printf("Parsing record %ld.\n", record.GetId());
        getline(&line, &len, buffer);
        size_t count = record.Import(line);
        for (size_t i=0; i<count; i++) {
            getline(&line, &len, buffer);
            line[strlen(line)-1] = '\0';
            size_t id = 0;
            Data data = ParseData(line, &id);
            const Field &field = fields.at(id);
            record.AddField(field, data);
        }
    }

    if (line != nullptr)
        free(line);

    fflush(buffer);
    fclose(buffer);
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

