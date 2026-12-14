
#include <stdio.h>
#include <stdbool.h>

#include "system_status.h"
#include "fault_detection.h"
#include "fault_logger.h"
#include "recovery_manager.h"

static int tests_passed = 0;
static int tests_failed = 0;

/* Report the result of one test */
static void check_result(const char *test_name, bool condition)
{
    if (condition)
    {
        printf("[PASS] %s\n", test_name);
        tests_passed++;
    }
    else
    {
        printf("[FAIL] %s\n", test_name);
        tests_failed++;
    }
}

/* Reset the software modules before each independent test */
static void reset_test_environment(void)
{
    system_status_init();
    status_register_init();
    fault_logger_init();
    fault_detection_init();
    recovery_manager_init();

    status_register_set(STATUS_POWER);
    system_status_set(SYSTEM_READY);
}

/* Run diagnostics and verify the expected result */
static void test_diagnostic_case(
    const char *name,
    SystemReadings readings,
    SystemStatus expected_status,
    FaultSeverity expected_severity,
    bool expected_fault_flag)
{
    printf("\n--- TEST: %s ---\n", name);

    reset_test_environment();

    fault_detection_run(readings);

    check_result(
        "System status",
        system_status_get() == expected_status
    );

    check_result(
        "Highest fault severity",
        fault_detection_get_highest_severity() == expected_severity
    );

    bool fault_flag =
        (status_register_get() & STATUS_FAULT) != 0;

    check_result(
        "Fault status register",
        fault_flag == expected_fault_flag
    );
}

/* Verify automatic and manual recovery protection */
static void test_recovery_with_active_faults(void)
{
    printf("\n--- TEST: RECOVERY WITH ACTIVE FAULTS ---\n");

    reset_test_environment();

    SystemReadings readings = {
        .temperature = 30.0f,
        .battery_voltage = 5.0f,
        .motor_rpm = 300,
        .communication_connected = false
    };

    fault_detection_run(readings);
    recovery_manager_auto_recover();

    check_result(
        "Automatic recovery does not clear active faults",
        (status_register_get() & STATUS_FAULT) != 0
    );

    check_result(
        "Manual recovery rejected while faults exist",
        recovery_manager_manual_recover() == false
    );

    check_result(
        "System remains in ERROR state",
        system_status_get() == SYSTEM_ERROR
    );
}

/* Verify recovery after a healthy diagnostic scan */
static void test_successful_recovery(void)
{
    printf("\n--- TEST: SUCCESSFUL RECOVERY ---\n");

    reset_test_environment();

    SystemReadings readings = {
        .temperature = 30.0f,
        .battery_voltage = 12.0f,
        .motor_rpm = 1500,
        .communication_connected = true
    };

    fault_detection_run(readings);
    recovery_manager_auto_recover();

    check_result(
        "Automatic recovery clears fault flag",
        (status_register_get() & STATUS_FAULT) == 0
    );

    check_result(
        "System returns to READY",
        system_status_get() == SYSTEM_READY
    );

    check_result(
        "Manual recovery succeeds",
        recovery_manager_manual_recover() == true
    );
}

int main(void)
{
    printf("\n========================================\n");
    printf("   EMBEDDED DIAGNOSTIC - TEST SUITE\n");
    printf("========================================\n");

    /* Test 1: Healthy sensor readings */
    test_diagnostic_case(
        "NORMAL SENSOR READINGS",
        (SystemReadings){30.0f, 12.0f, 1500, true},
        SYSTEM_READY,
        SEVERITY_LOW,
        false
    );

    /* Test 2: High temperature */
    test_diagnostic_case(
        "HIGH TEMPERATURE",
        (SystemReadings){85.0f, 12.0f, 1500, true},
        SYSTEM_ERROR,
        SEVERITY_HIGH,
        true
    );

    /* Test 3: Low battery */
    test_diagnostic_case(
        "LOW BATTERY VOLTAGE",
        (SystemReadings){30.0f, 5.0f, 1500, true},
        SYSTEM_ERROR,
        SEVERITY_HIGH,
        true
    );

    /* Test 4: Motor RPM too low */
    test_diagnostic_case(
        "LOW MOTOR RPM",
        (SystemReadings){30.0f, 12.0f, 300, true},
        SYSTEM_WARNING,
        SEVERITY_MEDIUM,
        true
    );

    /* Test 5: Motor RPM too high */
    test_diagnostic_case(
        "HIGH MOTOR RPM",
        (SystemReadings){30.0f, 12.0f, 5000, true},
        SYSTEM_WARNING,
        SEVERITY_MEDIUM,
        true
    );

    /* Test 6: Communication disconnected */
    test_diagnostic_case(
        "COMMUNICATION FAILURE",
        (SystemReadings){30.0f, 12.0f, 1500, false},
        SYSTEM_ERROR,
        SEVERITY_CRITICAL,
        true
    );

    /* Test 7: Multiple simultaneous faults */
    test_diagnostic_case(
        "MULTIPLE SIMULTANEOUS FAULTS",
        (SystemReadings){85.0f, 5.0f, 300, false},
        SYSTEM_ERROR,
        SEVERITY_CRITICAL,
        true
    );

    /* Test 8: Recovery protection */
    test_recovery_with_active_faults();

    /* Test 9: Successful recovery */
    test_successful_recovery();

    printf("\n========================================\n");
    printf("             TEST SUMMARY\n");
    printf("========================================\n");
    printf("Tests Passed : %d\n", tests_passed);
    printf("Tests Failed : %d\n", tests_failed);
    printf("Total Tests  : %d\n", tests_passed + tests_failed);

    if (tests_failed == 0)
    {
        printf("\nRESULT: ALL TESTS PASSED!\n");
    }
    else
    {
        printf("\nRESULT: SOME TESTS FAILED.\n");
    }

    printf("========================================\n");

    return (tests_failed == 0) ? 0 : 1;
}