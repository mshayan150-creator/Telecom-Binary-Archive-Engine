/*
    Name: [Student Name]
    Student ID: [Student ID]
    Due Date: March 6th, at 11:59pm
    Course: CIS*2500

    By including this statement in this header comment, 
    I certify that I have read and understood the University policy on academic integrity.

    I assert that this work is 100% my own. 
    
    I have appropriately acknowledged all material 
    (code, data, images, ideas or words) that I have used, 
    whether directly quoted or paraphrased.
    
    Furthermore, I certify that this assignment was prepared by me specifically for the CIS*2500 Winter 2026 course.
*/
#include "telecom_a2.h"
#include <stdio.h>

/*
Purpose: Test and demonstrate all major functions of the assignment.
Parameters: None
Example:
    Run the program to load a CSV file, convert it to binary, validate and restore data,
    perform recursive analytics, and manage a linked list of log entries.
Effect:
    - Loads log entries from a CSV file into a dynamically allocated array.
    - Converts the array to a binary file.
    - Frees the array memory safely.
    - Validates the binary file and restores the data into a new array.
    - Calculates the total data usage and maximum usage recursively.
    - Builds a linked list from the binary file.
    - Counts dropped calls for a specified tower recursively.
    - Removes logs for a specified user from the linked list.
    - Destroys the linked list and frees all memory.
Return:
    0 on success, 1 if CSV loading fails.
*/
int main() {
    int count;

    // Task 1: Load CSV and convert to binary
    LogEntry* logs = loadFromCSV("network_logs.csv", &count);
    if (!logs) {
        printf("Failed to load CSV file.\n");
        return 1;
    }

    convertToBinary("test.bin", logs, count);
    freeArchive(&logs);

    // Task 2: Validate and restore from binary
    if (validateBinaryArchive("test.bin")) {
        logs = restoreFromBinary("test.bin", &count);
        if (!logs) {
            printf("Failed to restore from binary.\n");
            return 1;
        }
    }

    // Task 3: Recursively calculate total and max usage
    float total = recursiveTotalUsage(logs, count);
    float max = recursiveMaxUsage(logs, count);
    printf("Total data usage: %.2f MB\n", total);
    printf("Max data usage: %.2f MB\n", max);
    freeArchive(&logs);

    // Task 4: Linked list operations
    LogNode* list = buildLogListFromBinary("test.bin");
    int dropped = countDroppedCalls(list, 101);
    printf("Dropped calls on tower 101: %d\n", dropped);

    removeUserLogs(&list, "UID-0001");
    destroyLogList(&list);

    return 0;
}