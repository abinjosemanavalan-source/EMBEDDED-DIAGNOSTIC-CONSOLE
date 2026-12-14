
#include <stdio.h>
#include <stdbool.h>

#include "system_status.h"
#include "fault_detection.h"
#include "fault_logger.h"
#include "recovery_manager.h"

/* ==========================================
   TEST COUNTERS
========================================== */

static int tests_passed = 0;
static int tests_failed = 0;

/* ==========================================
   CHECK TEST RESULT
========================================== */

static void check_result(const char *name, bool condition)
{
    if (condition)
    {
        printf("[PASS] %s\n", name);
        tests_passed++;
    }
    else
    {
        printf("[FAIL] %s\n", name);
        tests_failed++;
    }
}

/* ==========================================
   RESET TEST ENVIRONMENT
========================================== */

static void reset_environment(void)
{
    system_status_init();
    status_register_init();
    fault_logger_init();
    fault_detection_init();
    recovery_manager_init();

    status_register_set(STATUS_POWER);
    system_status_set(SYSTEM_READY);
}

/* ==========================================
   RUN BOUNDARY TEST
========================================== */

static void run_boundary_test(
    const char *name,
    SystemReadings readings,
    SystemStatus expected_status,
    FaultSeverity expected_severity,
    bool expected_fault)
{
    printf("\n--- %s ---\n", name);

    reset_environment();

    /* Execute fault detection */
    fault_detection_run(readings);

    /* Check system status */
    check_result(
        "System status is correct",
        system_status_get() == expected_status
    );

    /* Check fault severity */
    check_result(
        "Fault severity is correct",
        fault_detection_get_highest_severity() == expected_severity
    );

    /* Check fault register */
    bool actual_fault =
        (status_register_get() & STATUS_FAULT) != 0;

    check_result(
        "Fault register is correct",
        actual_fault == expected_fault
    );
}

/* ==========================================
   MAIN TEST FUNCTION
========================================== */

int main(void)
{
    printf("\n========================================\n");
    printf("     BOUNDARY VALUE TEST SUITE\n");
    printf("========================================\n");

    /* ======================================
       TEMPERATURE BOUNDARY TESTS
    ====================================== */

    run_boundary_test(
        "TEMPERATURE EXACTLY 70 C",
        (SystemReadings){70.0f, 12.0f, 1500, true},
        SYSTEM_READY,
        SEVERITY_LOW,
        false
    );

    run_boundary_test(
        "TEMPERATURE ABOVE 70 C",
        (SystemReadings){70.1f, 12.0f, 1500, true},
        SYSTEM_ERROR,
        SEVERITY_HIGH,
        true
    );

    /* ======================================
       BATTERY VOLTAGE BOUNDARY TESTS
    ====================================== */

    run_boundary_test(
        "BATTERY EXACTLY 11 V",
        (SystemReadings){30.0f, 11.0f, 1500, true},
        SYSTEM_READY,
        SEVERITY_LOW,
        false
    );

    run_boundary_test(
        "BATTERY BELOW 11 V",
        (SystemReadings){30.0f, 10.9f, 1500, true},
        SYSTEM_ERROR,
        SEVERITY_HIGH,
        true
    );

    /* ======================================
       MOTOR RPM LOWER BOUNDARY TESTS
    ====================================== */

    run_boundary_test(
        "MOTOR RPM EXACTLY 500",
        (SystemReadings){30.0f, 12.0f, 500, true},
        SYSTEM_READY,
        SEVERITY_LOW,
        false
    );

    run_boundary_test(
        "MOTOR RPM BELOW 500",
        (SystemReadings){30.0f, 12.0f, 499, true},
        SYSTEM_WARNING,
        SEVERITY_MEDIUM,
        true
    );

    /* ======================================
       MOTOR RPM UPPER BOUNDARY TESTS
    ====================================== */

    run_boundary_test(
        "MOTOR RPM EXACTLY 3000",
        (SystemReadings){30.0f, 12.0f, 3000, true},
        SYSTEM_READY,
        SEVERITY_LOW,
        false
    );

    run_boundary_test(
        "MOTOR RPM ABOVE 3000",
        (SystemReadings){30.0f, 12.0f, 3001, true},
        SYSTEM_WARNING,
        SEVERITY_MEDIUM,
        true
    );

    /* ======================================
       TEST SUMMARY
    ====================================== */

    printf("\n========================================\n");
    printf("          BOUNDARY TEST SUMMARY\n");
    printf("========================================\n");

    printf("Tests Passed : %d\n", tests_passed);
    printf("Tests Failed : %d\n", tests_failed);
    printf("Total Tests  : %d\n", tests_passed + tests_failed);

    if (tests_failed == 0)
    {
        printf("\nRESULT: ALL BOUNDARY TESTS PASSED!\n");
    }
    else
    {
        printf("\nRESULT: BOUNDARY TESTS FAILED.\n");
    }

    printf("========================================\n");

    return (tests_failed == 0) ? 0 : 1;
}
