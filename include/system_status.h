
#ifndef SYSTEM_STATUS_H
#define SYSTEM_STATUS_H

#include <stdint.h>

/* System states */
typedef enum
{
    SYSTEM_OFFLINE = 0,
    SYSTEM_INITIALIZING,
    SYSTEM_READY,
    SYSTEM_WARNING,
    SYSTEM_ERROR
} SystemStatus;

/* Status register bit definitions */
#define STATUS_POWER  (1u << 0)
#define STATUS_SENSOR (1u << 1)
#define STATUS_MOTOR  (1u << 2)
#define STATUS_COMM   (1u << 3)
#define STATUS_FAULT  (1u << 4)

/* System status functions */
void system_status_init(void);
void system_status_set(SystemStatus status);
SystemStatus system_status_get(void);
const char *system_status_string(SystemStatus status);
void system_status_display(void);

/* Status register functions */
void status_register_init(void);
void status_register_set(uint8_t flags);
void status_register_clear(uint8_t flags);
uint8_t status_register_get(void);
void status_register_display(void);

#endif
