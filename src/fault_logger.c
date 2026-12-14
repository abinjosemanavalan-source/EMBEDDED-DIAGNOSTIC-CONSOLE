
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "fault_logger.h"

#define LOG_FILE "logs/fault_history.txt"
#define DESCRIPTION_LENGTH 128

static FaultRecord fault_history[MAX_FAULT_RECORDS];
static char description_storage[MAX_FAULT_RECORDS][DESCRIPTION_LENGTH];

static uint32_t record_count = 0;
static uint32_t next_sequence = 1;


/* Remove the oldest record when memory is full */
static void remove_oldest_record(void)
{
    if (record_count == 0)
        return;

    for (uint32_t i = 1; i < record_count; i++)
    {
        fault_history[i - 1] = fault_history[i];

        strncpy(
            description_storage[i - 1],
            description_storage[i],
            DESCRIPTION_LENGTH - 1
        );

        description_storage[i - 1][DESCRIPTION_LENGTH - 1] = '\0';

        fault_history[i - 1].description =
            description_storage[i - 1];
    }

    record_count--;
}


/* Load historical records and normalize sequence numbers */
static void load_fault_history(void)
{
    FILE *file = fopen(LOG_FILE, "r");

    if (file == NULL)
        return;

    char line[256];

    while (fgets(line, sizeof(line), file) != NULL)
    {
        unsigned int old_sequence;
        unsigned int code;
        int severity;

        char description[DESCRIPTION_LENGTH];

        int matched = sscanf(
            line,
            "Sequence: %u | F-%u | Severity: %d | %127[^\n]",
            &old_sequence,
            &code,
            &severity,
            description
        );

        if (matched != 4)
            continue;

        if (code > UINT16_MAX ||
            severity < SEVERITY_LOW ||
            severity > SEVERITY_CRITICAL)
        {
            continue;
        }

        /* Historical sequence values may be duplicated.
           Assign a fresh sequence based on record order. */
        (void)old_sequence;

        if (record_count >= MAX_FAULT_RECORDS)
        {
            remove_oldest_record();
        }

        FaultRecord *record = &fault_history[record_count];

        record->sequence = next_sequence++;
        record->fault_code = (uint16_t)code;
        record->severity = (FaultSeverity)severity;

        strncpy(
            description_storage[record_count],
            description,
            DESCRIPTION_LENGTH - 1
        );

        description_storage[record_count][DESCRIPTION_LENGTH - 1] = '\0';

        record->description = description_storage[record_count];

        record_count++;
    }

    fclose(file);
}


/* Initialize logger */
void fault_logger_init(void)
{
    record_count = 0;
    next_sequence = 1;

    load_fault_history();

    printf("Fault Logger : INITIALIZED\n");

    printf(
        "Previous Records Loaded : %u\n",
        (unsigned int)record_count
    );
}


/* Add a new fault record */
void fault_logger_add(
    uint16_t code,
    FaultSeverity severity,
    const char *description
)
{
    if (description == NULL)
    {
        printf("[LOGGER] Invalid fault description!\n");
        return;
    }

    if (severity < SEVERITY_LOW ||
        severity > SEVERITY_CRITICAL)
    {
        printf("[LOGGER] Invalid fault severity!\n");
        return;
    }

    if (record_count >= MAX_FAULT_RECORDS)
    {
        remove_oldest_record();
    }

    FaultRecord *record = &fault_history[record_count];

    record->sequence = next_sequence++;
    record->fault_code = code;
    record->severity = severity;

    strncpy(
        description_storage[record_count],
        description,
        DESCRIPTION_LENGTH - 1
    );

    description_storage[record_count][DESCRIPTION_LENGTH - 1] = '\0';

    record->description = description_storage[record_count];

    record_count++;

    FILE *file = fopen(LOG_FILE, "a");

    if (file == NULL)
    {
        printf("[LOGGER] Unable to open log file!\n");
        return;
    }

    fprintf(
        file,
        "Sequence: %u | F-%03u | Severity: %d | %s\n",
        (unsigned int)record->sequence,
        (unsigned int)record->fault_code,
        (int)record->severity,
        record->description
    );

    fclose(file);
}


/* Display fault history */
void fault_logger_display(void)
{
    printf("\n========== FAULT HISTORY ==========\n");

    if (record_count == 0)
    {
        printf("No fault records available.\n");
    }

    for (uint32_t i = 0; i < record_count; i++)
    {
        printf(
            "Record #%u\n",
            (unsigned int)fault_history[i].sequence
        );

        printf(
            "Fault Code : F-%03u\n",
            (unsigned int)fault_history[i].fault_code
        );

        printf(
            "Severity   : %s\n",
            fault_severity_string(fault_history[i].severity)
        );

        printf(
            "Description: %s\n\n",
            fault_history[i].description
        );
    }

    printf(
        "Total Records Loaded: %u\n",
        (unsigned int)record_count
    );

    printf("===================================\n");
}
