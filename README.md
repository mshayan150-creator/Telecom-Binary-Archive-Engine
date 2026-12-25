# Telecom Binary Archive Engine

A modular C11 application for converting telecom call-detail records from CSV into binary archives, restoring records, and performing in-memory analytics.

## Capabilities

- Dynamically allocate record arrays and serialize records to binary files.
- Validate archive size and restore records for subsequent processing.
- Calculate aggregate and maximum data usage recursively.
- Construct singly linked lists from archived records, count dropped calls by tower, and remove records by user.
- Release allocated arrays and linked-list nodes.

## Architecture

| Module | Responsibility |
| --- | --- |
| migration.c | CSV ingestion and binary serialization |
| archive.c | Archive validation and restoration |
| analytics.c | Recursive usage aggregation |
| linked_list.c | Linked-list construction, filtering and cleanup |
| main.c | Demonstration of the processing pipeline |
| telecom_a2.h | Shared data structures and interfaces |

## Build and run

Requires GCC and Make.

```sh
make
./telecom_archive
make clean
```

Provide a compatible `network_logs.csv` in the working directory before running. The demonstration writes `test.bin`. Records contain user ID, call duration, data usage, tower ID and success status.

## Engineering considerations

The binary format stores native C structures and is not guaranteed portable across architectures or compiler layouts. Recursive analytics use stack space proportional to record count. Archive validation is structural rather than cryptographic. Further improvements include portable serialization, malformed-input testing and iterative analytics for large datasets.

Originally developed for CIS*2500 at the University of Guelph. Academic project by Muhammad Shayan.
