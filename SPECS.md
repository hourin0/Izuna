# Izuna file format specification

## File header, signature
Izuna's data file's header is 32 bytes long. The unused fields are padded
with 0.

First 4 bytes of the file is Izuna's signature (0x1216FFAA).

Right next to it is the string "IZUNA" and a NULL character.

The next byte contains Izuna's major version, followed by a period ("."),
and Izuna's minor version.

The next 4 bytes contains the primary key field's ID for this Izuna table.

## Index section
Right next to the header is Izuna's index section, which contains
information about fields, records (their names and where to find them in the
file).

The Index section is marked with [IZUNA:INDEX].

Each entry is a line, separated by \x1F (unit separator).

First field in the entry is the ID. The second field is the field name (for
records, the second field is unused and ignored). The last field is the byte
offset from Izuna's Data section.

Byte offset: how many bytes after the closing square bracket of the Data
section is the entry's data stored. It starts from 0, which means the byte
right after the closing square bracket has the offset of 0, and so on.

## Data section
The Data section is marked with [IZUNA:DATA], and spans to the end of the file.

Data section contains the actual data for entries in the Index section.

The first field always contains the entry's type: String, Integer and Real if
the entry is a field's data, Record if the entry is a record's data. The second
field always contains the entry's ID, matching with the ID in the Index
section.

