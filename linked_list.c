#include "telecom_a2.h"
#include <string.h>

/*
Purpose: Build a linked list of LogNode from a binary file.
Parameters:
    binFilename - binary file to read
Example:
    LogNode* head = buildLogListFromBinary("logs.bin");
Effect:
    Dynamically allocates linked list nodes.
Return:
    pointer to head of linked list
*/
LogNode* buildLogListFromBinary(char *binFilename) {
    FILE *fp = fopen(binFilename, "rb");
    if (!fp) return NULL;

    LogNode *head = NULL, *tail = NULL;
    LogEntry temp;

    while (fread(&temp, sizeof(LogEntry), 1, fp) == 1) {
        LogNode* node = malloc(sizeof(LogNode));
        if (!node) {
            destroyLogList(&head);
            fclose(fp);
            return NULL;
        }
        node->data = temp;
        node->next = NULL;

        if (!head) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }

    fclose(fp);
    return head;
}

/*
Purpose: Recursively count dropped calls on a tower.
Parameters:
    head    - linked list head
    towerID - tower to check
Example:
    int dropped = countDroppedCalls(head, 101);
Effect:
    Recursively traverses list.
Return:
    number of dropped calls
*/
int countDroppedCalls(LogNode *head, int towerID) {
    if (!head) return 0;
    int current = (head->data.towerID == towerID && head->data.successCode == 0) ? 1 : 0;
    return current + countDroppedCalls(head->next, towerID);
}

/*
Purpose: Remove all logs belonging to targetUID.
Parameters:
    head      - pointer to linked list head pointer
    targetUID - userID to remove
Example:
    removeUserLogs(&head, "UID-1234");
Effect:
    Frees memory of removed nodes, updates pointers
Return:
    void
*/
void removeUserLogs(LogNode **head, char *targetUID) {
    if (!head || !*head) return;

    LogNode *current = *head;

    while (current && strcmp(current->data.userID, targetUID) == 0) {
        LogNode *temp = current;
        current = current->next;
        free(temp);
    }
    *head = current;

    if (!current) return;

    LogNode *prev = current;
    current = current->next;

    while (current) {
        if (strcmp(current->data.userID, targetUID) == 0) {
            LogNode *temp = current;
            prev->next = current->next;
            current = current->next;
            free(temp);
        } else {
            prev = current;
            current = current->next;
        }
    }
}

/*
Purpose: Free entire linked list.
Parameters:
    head - pointer to linked list head pointer
Example:
    destroyLogList(&head);
Effect:
    Frees all memory, sets head to NULL
Return:
    void
*/
void destroyLogList(LogNode **head) {
    if (!head || !*head) return;
    LogNode *current = *head;
    while (current) {
        LogNode *temp = current;
        current = current->next;
        free(temp);
    }
    *head = NULL;
}