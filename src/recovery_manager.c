
#include <stdio.h>
#include "recovery_manager.h"
#include "system_status.h"

static bool diagnostic_completed = false;

/* All diagnostic fault flags */
#define DIAGNOSTIC_FAULT_FLAGS \
    (STATUS_SENSOR | STATUS_MOTOR | STATUS_COMM | STATUS_FAULT)

void recovery_manager_init(void)
{
    diagnostic_completed = false;
}

/* Automatic recovery after a healthy diagnostic scan */
void recovery_manager_auto_recover(void)
{
    diagnostic_completed = true;

    printf("\n========== AUTOMATIC RECOVERY ==========\n");

    uint8_t register_value = status_register_get();

    if (register_value & STATUS_FAULT)
    {
        printf("Active faults detected.\n");
        printf("Automatic recovery postponed.\n");
        printf("System Status : %s\n",
               system_status_string(system_status_get()));
        printf("========================================\n");
        return;
    }

    /* Clear diagnostic flags but preserve power status */
    status_register_clear(DIAGNOSTIC_FAULT_FLAGS);

    system_status_set(SYSTEM_READY);

    printf("Hardware conditions : HEALTHY\n");
    printf("Automatic recovery  : SUCCESS\n");
    printf("System Status       : READY\n");
    printf("Fault History       : PRESERVED\n");
    printf("========================================\n");
}

/* Manual recovery requested by the user */
bool recovery_manager_manual_recover(void)
{
    printf("\n========== MANUAL RECOVERY ==========\n");

    if (!diagnostic_completed)
    {
        printf("[WARNING] No diagnostic scan completed yet.\n");
        printf("Run diagnostics before requesting recovery.\n");
        printf("=====================================\n");
        return false;
    }

    uint8_t register_value = status_register_get();

    if (register_value & STATUS_FAULT)
    {
        printf("[ERROR] Active faults still exist.\n");
        printf("Recovery operation rejected.\n");
        printf("Resolve the faults and run diagnostics again.\n");
        printf("=====================================\n");
        return false;
    }

    /* Clear diagnostic flags but preserve power status */
    status_register_clear(DIAGNOSTIC_FAULT_FLAGS);

    system_status_set(SYSTEM_READY);

    printf("Hardware conditions : HEALTHY\n");
    printf("Manual recovery     : SUCCESS\n");
    printf("System Status       : READY\n");
    printf("Fault History       : PRESERVED\n");
    printf("=====================================\n");

    return true;
}
