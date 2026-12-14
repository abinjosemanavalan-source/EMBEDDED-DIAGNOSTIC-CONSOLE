
#ifndef FAULT_DETECTION_H
#define FAULT_DETECTION_H

#include <stdbool.h>
#include <stdint.h>

/* Fault severity levels */
typedef enum
{
    SEVERITY_LOW = 0,
    SEVERITY_MEDIUM,
    SEVERITY_HIGH,
    SEVERITY_CRITICAL
} FaultSeverity;

/* Fault information */
typedef struct
{
    uint16_t fault_code;
    FaultSeverity severity;
    const char *description;
    bool active;
} Fault;

/* Hardware monitoring data */
typedef struct
{
    float temperature;
    float battery_voltage;
    uint16_t motor_rpm;
    bool communication_connected;
} SystemReadings;

/* Fault detection functions */
void fault_detection_init(void);

void fault_detection_run(SystemReadings readings);

const char *fault_severity_string(FaultSeverity severity);
FaultSeverity fault_detection_get_highest_severity(void);

#endif
