# Izuna file format specification
Note: every numeric values (ID, byte offset, line counts) are stored as a
decimal string, unless noted otherwise.

## File header, signature
**Note: Numeric fields in the header is stored as binary and not decimal strings.**

Izuna's data file's header is 32 bytes long. The unused fields are padded with
0 to reserve space for future updates.

First 4 bytes of the file is Izuna's signature (0x1216FFAA).

Right next to it is the string "IZUNA" and a NULL character.

Next is Izuna's version number:
- The major version, stored as a 2-character decimal string.
- Followed by a dot (".").
- Finally, the minor version, also stored as a 2-character decimal string.

The next 4 bytes contains the primary key field's ID for this Izuna table.
If the Izuna has no primary keys, then the value of the string `__IZUNA_NOPRIM__`
hashed will be written.
 
## Index section
Right next to the header is Izuna's index section, which contains information
about fields, records (their names and where to find them in the file).

The Index section is marked with [IZUNA:INDEX].

Each entry is a line, separated by \x1F (unit separator).

For fields, the first field in the entry is the ID. The second field is the
field name. The last field is the byte offset from Izuna's Data section.

For records, the first field in the entry is the value of the string
`__IZUNA_RECORD__` hashed with `izuna::Hash()`. The second field is the
record's ID (record ID and field ID are separated, thus a record can have the
same ID as a field). The last field is the byte offset from the Data section.

Byte offset: how many bytes after the closing square bracket of the Data
section is the entry's data stored. It starts from 0, which means the byte
right after the closing square bracket has the offset of 0, and so on.

## Data section
The Data section is marked with [IZUNA:DATA], and spans to the end of the file.

Data section contains the actual data for entries in the Index section.

Each entry in the Data section is structured as follows:
- A string, contains "String", "Float", or "Integer" if this is the data
entry for a Field. For a Record this always says "Record".
- Entry ID, matching the ID in the Index section.
- For a Record, the third value tells how many lines the data for
this record spans.

If the previous entry is a Record, the next entries will be that record's data,
structured as below:
- Field ID.
- Data.

