#include "telecom_a2.h"

/*
Purpose: Validate a binary archive.
Parameters:
    binFilename - binary file to validate
Example:
    int valid = validateBinaryArchive("logs.bin");
Effect:
    Checks file size is multiple of sizeof(LogEntry)
Return:
    1 if valid, 0 if invalid
*/
int validateBinaryArchive(char *binFilename) {
    FILE *fp = fopen(binFilename, "rb");
    if (!fp) return 0;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fclose(fp);
    if (size == 0 || size % sizeof(LogEntry) != 0) return 0;
    return 1;
}

/*
Purpose: Restore LogEntry array from a binary archive.
Parameters:
    binFilename - binary file to read
    count       - pointer to store number of logs
Example:
    LogEntry* logs = restoreFromBinary("logs.bin", &n);
Effect:
    Allocates memory on heap for LogEntry array.
Return:
    Pointer to LogEntry array if successful, NULL otherwise
*/
LogEntry* restoreFromBinary(char *binFilename, int *count) {
    FILE *fp = fopen(binFilename, "rb");
    if (!fp) {
        *count = 0;
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    if (size == 0 || size % sizeof(LogEntry) != 0) {
        fclose(fp);
        *count = 0;
        return NULL;
    }

    int n = size / sizeof(LogEntry);
    LogEntry* logs = malloc(sizeof(LogEntry) * n);
    if (!logs) {
        fclose(fp);
        *count = 0;
        return NULL;
    }

    fread(logs, sizeof(LogEntry), n, fp);
    fclose(fp);
    *count = n;
    return logs;
}