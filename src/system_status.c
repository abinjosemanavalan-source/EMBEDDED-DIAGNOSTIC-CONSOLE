



#include <stdio.h>
#include "system_status.h"

static SystemStatus current_status = SYSTEM_OFFLINE;

void system_status_init(void)
{
    current_status = SYSTEM_INITIALIZING;
}

void system_status_set(SystemStatus status)
{
    current_status = status;
}

SystemStatus system_status_get(void)
{
    return current_status;
}

const char *system_status_string(SystemStatus status)
{
    switch (status)
    {
        case SYSTEM_OFFLINE:
            return "OFFLINE";

        case SYSTEM_INITIALIZING:
            return "INITIALIZING";

        case SYSTEM_READY:
            return "READY";

        case SYSTEM_WARNING:
            return "WARNING";

        case SYSTEM_ERROR:
            return "ERROR";

        default:
            return "UNKNOWN";
    }
}

void system_status_display(void)
{
    printf("System Status : %s\n",
           system_status_string(current_status));
}
static uint8_t status_register = 0;

void status_register_init(void)
{
    status_register = 0;
}

void status_register_set(uint8_t flags)
{
    status_register |= flags;
}

void status_register_clear(uint8_t flags)
{
    status_register &= (uint8_t)~flags;
}

uint8_t status_register_get(void)
{
    return status_register;
}

void status_register_display(void)
{
    printf("Status Register : 0x%02X\n",
           (unsigned int)status_register);
}