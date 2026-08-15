#include "telecom_a2.h"

/*
Purpose: Load log entries from a CSV file into a dynamically allocated array.
Parameters:
    filename - CSV file to read
    count    - pointer to store number of entries read
Example:
    int n;
    LogEntry* logs = loadFromCSV("logs.csv", &n);
Effect:
    Allocates memory on heap for LogEntry array.
Return:
    Pointer to LogEntry array if successful, NULL otherwise.
*/
LogEntry* loadFromCSV(char *filename, int *count) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        *count = 0;
        return NULL;
    }

    int capacity = 10;
    int size = 0;
    LogEntry* logs = malloc(sizeof(LogEntry) * capacity);
    if (!logs) {
        *count = 0;
        fclose(fp);
        return NULL;
    }

    char buffer[MAX_BUFFER_LEN];
    while (fgets(buffer, MAX_BUFFER_LEN, fp)) {
        if (size >= capacity) {
            capacity *= 2;
            LogEntry* temp = realloc(logs, sizeof(LogEntry) * capacity);
            if (!temp) {
                free(logs);
                *count = 0;
                fclose(fp);
                return NULL;
            }
            logs = temp;
        }
        sscanf(buffer, "%19[^,],%d,%f,%d,%d", 
               logs[size].userID,
               &logs[size].duration,
               &logs[size].dataUsage,
               &logs[size].towerID,
               &logs[size].successCode);
        size++;
    }

    fclose(fp);
    *count = size;
    return logs;
}

/*
Purpose: Write entire LogEntry array to a binary file in a single fwrite.
Parameters:
    binFilename - output binary file
    logs        - array of LogEntry
    count       - number of LogEntry
Example:
    convertToBinary("logs.bin", logs, n);
Effect:
    Creates binary archive of logs.
Return:
    void
*/
void convertToBinary(char *binFilename, LogEntry *logs, int count) {
    if (!logs || count <= 0) return;
    FILE *fp = fopen(binFilename, "wb");
    if (!fp) return;

    fwrite(logs, sizeof(LogEntry), count, fp);  // exactly one fwrite
    fclose(fp);
}

/*
Purpose: Free dynamically allocated LogEntry array.
Parameters:
    logs - pointer to pointer to LogEntry array
Example:
    freeArchive(&logs);
Effect:
    Frees memory and sets pointer to NULL.
Return:
    void
*/
void freeArchive(LogEntry **logs) {
    if (logs && *logs) {
        free(*logs);
        *logs = NULL;
    }
}