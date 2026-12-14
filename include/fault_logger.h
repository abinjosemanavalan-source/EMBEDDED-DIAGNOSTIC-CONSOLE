
#ifndef FAULT_LOGGER_H
#define FAULT_LOGGER_H

#include <stdint.h>
#include "fault_detection.h"

#define MAX_FAULT_RECORDS 20

typedef struct
{
    uint32_t sequence;
    uint16_t fault_code;
    FaultSeverity severity;
    const char *description;

} FaultRecord;

void fault_logger_init(void);

void fault_logger_add(
    uint16_t code,
    FaultSeverity severity,
    const char *description
);

void fault_logger_display(void);

#endif
