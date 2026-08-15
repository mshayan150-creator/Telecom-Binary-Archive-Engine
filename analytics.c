#include "telecom_a2.h"

/*
Purpose: Recursively sum all dataUsage values.
Parameters:
    logs        - array of LogEntry
    recordCount - number of logs
Example:
    float total = recursiveTotalUsage(logs, n);
Effect:
    Uses recursion only, no loops.
Return:
    sum of dataUsage
*/
float recursiveTotalUsage(LogEntry *logs, int recordCount) {
    if (recordCount == 0) return 0.0f;
    return logs[recordCount - 1].dataUsage + recursiveTotalUsage(logs, recordCount - 1);
}

/*
Purpose: Recursively find maximum dataUsage value.
Parameters:
    logs        - array of LogEntry
    recordCount - number of logs
Example:
    float maxUsage = recursiveMaxUsage(logs, n);
Effect:
    Uses recursion only, no loops.
Return:
    maximum dataUsage
*/
float recursiveMaxUsage(LogEntry *logs, int recordCount) {
    if (recordCount == 1) return logs[0].dataUsage;
    float maxRest = recursiveMaxUsage(logs, recordCount - 1);
    return (logs[recordCount - 1].dataUsage > maxRest) ? logs[recordCount - 1].dataUsage : maxRest;
}