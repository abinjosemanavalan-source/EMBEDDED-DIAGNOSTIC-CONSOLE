#include <stdio.h>
#include "fault_logger.h"
#include "fault_detection.h"
#include "system_status.h"

static FaultSeverity highest_severity;
static int fault_count;

void fault_detection_init(void)
{
    highest_severity = SEVERITY_LOW;
    fault_count = 0;

    printf("Fault Detection Engine : INITIALIZED\n");
}

const char *fault_severity_string(FaultSeverity severity)
{
    switch (severity)
    {
        case SEVERITY_LOW:      return "LOW";
        case SEVERITY_MEDIUM:   return "MEDIUM";
        case SEVERITY_HIGH:     return "HIGH";
        case SEVERITY_CRITICAL: return "CRITICAL";
        default:                return "UNKNOWN";
    }
}

void fault_detection_run(SystemReadings readings)
{
    highest_severity = SEVERITY_LOW;
    fault_count = 0;

       /* Clear previous diagnostic fault flags.
       Preserve STATUS_POWER. */
    status_register_clear(
        STATUS_SENSOR |
        STATUS_MOTOR  |
        STATUS_COMM   |
        STATUS_FAULT
    );
  

    printf("\n========== DIAGNOSTIC SCAN ==========\n");

    /* F-101: Temperature fault */
    if (readings.temperature > 70.0f)
    {
        printf("[FAULT] F-101 | Temperature too high\n");
        printf("Severity: HIGH\n");

        fault_logger_add(
            101,
            SEVERITY_HIGH,
            "Temperature too high"
        );

        status_register_set(STATUS_SENSOR);

        if (highest_severity < SEVERITY_HIGH)
            highest_severity = SEVERITY_HIGH;

        fault_count++;
    }

    /* F-102: Battery fault */
    if (readings.battery_voltage < 11.0f)
    {
        printf("[FAULT] F-102 | Battery voltage too low\n");
        printf("Severity: HIGH\n");

        fault_logger_add(
            102,
            SEVERITY_HIGH,
            "Battery voltage too low"
        );

        status_register_set(STATUS_SENSOR);

        if (highest_severity < SEVERITY_HIGH)
            highest_severity = SEVERITY_HIGH;

        fault_count++;
    }

    /* F-103: Motor fault */
    if (readings.motor_rpm < 500 || readings.motor_rpm > 3000)
    {
        printf("[FAULT] F-103 | Motor speed abnormal\n");
        printf("Severity: MEDIUM\n");

        fault_logger_add(
            103,
            SEVERITY_MEDIUM,
            "Motor speed abnormal"
        );

        status_register_set(STATUS_MOTOR);

        if (highest_severity < SEVERITY_MEDIUM)
            highest_severity = SEVERITY_MEDIUM;

        fault_count++;
    }

    /* F-104: Communication fault */
    if (!readings.communication_connected)
    {
        printf("[FAULT] F-104 | Communication disconnected\n");
        printf("Severity: CRITICAL\n");

        fault_logger_add(
            104,
            SEVERITY_CRITICAL,
            "Communication disconnected"
        );

        status_register_set(STATUS_COMM);

        if (highest_severity < SEVERITY_CRITICAL)
            highest_severity = SEVERITY_CRITICAL;

        fault_count++;
    }

    /* Update overall system condition */
    if (fault_count > 0)
    {
        status_register_set(STATUS_FAULT);

        if (highest_severity >= SEVERITY_HIGH)
            system_status_set(SYSTEM_ERROR);
        else
            system_status_set(SYSTEM_WARNING);
    }
    else
    {
        system_status_set(SYSTEM_READY);
    }

    printf("\nTotal Faults : %d\n", fault_count);

    printf("Highest Severity : %s\n",
           fault_severity_string(highest_severity));

    printf("========== SCAN COMPLETE ==========\n");
}

FaultSeverity fault_detection_get_highest_severity(void)
{
    return highest_severity;
}