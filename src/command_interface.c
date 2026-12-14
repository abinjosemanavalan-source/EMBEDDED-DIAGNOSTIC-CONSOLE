
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

#include "command_interface.h"
#include "system_status.h"
#include "fault_detection.h"
#include "fault_logger.h"
#include "recovery_manager.h"

#define INPUT_SIZE 128

/* ==========================================
   READ COMPLETE INPUT LINE
========================================== */

static bool read_input(const char *prompt, char *buffer, size_t size)
{
    int ch;

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buffer, (int)size, stdin) == NULL)
        return false;

    size_t len = strlen(buffer);

    /* Check whether the input line was truncated */
    if (len > 0 && buffer[len - 1] != '\n')
    {
        ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Clear remaining input */
            }

            printf("[ERROR] Input is too long. Try again.\n");
            buffer[0] = '\0';
            return true;
        }
    }

    buffer[strcspn(buffer, "\r\n")] = '\0';

    return true;
}

/* ==========================================
   READ MENU CHOICE
========================================== */

static bool read_choice(int *choice)
{
    char buffer[INPUT_SIZE];
    char *end;

    if (!read_input("\nEnter your choice: ",
                    buffer, sizeof(buffer)))
        return false;

    errno = 0;

    long value = strtol(buffer, &end, 10);

    while (*end == ' ' || *end == '\t')
        end++;

    if (errno != 0 ||
        end == buffer ||
        *end != '\0' ||
        value < 0 ||
        value > INT_MAX)
    {
        printf("[ERROR] Invalid command. Try again.\n");
        return true;
    }

    *choice = (int)value;

    return true;
}

/* ==========================================
   READ FLOAT SENSOR VALUE
========================================== */

static bool read_float_value(const char *prompt, float *value)
{
    char buffer[INPUT_SIZE];
    char *end;

    while (1)
    {
        if (!read_input(prompt, buffer, sizeof(buffer)))
            return false;

        errno = 0;

        float result = strtof(buffer, &end);

        while (*end == ' ' || *end == '\t')
            end++;

        if (errno == 0 &&
            end != buffer &&
            *end == '\0' &&
            isfinite(result))
        {
            *value = result;
            return true;
        }

        printf("[ERROR] Enter a valid finite number.\n");
    }
}

/* ==========================================
   READ MOTOR RPM
========================================== */

static bool read_motor_rpm(uint16_t *rpm)
{
    char buffer[INPUT_SIZE];
    char *end;

    while (1)
    {
        if (!read_input("Motor RPM: ",
                        buffer, sizeof(buffer)))
            return false;

        errno = 0;

        unsigned long value = strtoul(buffer, &end, 10);

        while (*end == ' ' || *end == '\t')
            end++;

        if (errno == 0 &&
            end != buffer &&
            *end == '\0' &&
            buffer[0] != '-' &&
            value <= UINT16_MAX)
        {
            *rpm = (uint16_t)value;
            return true;
        }

        printf("[ERROR] Enter a valid RPM value (0-65535).\n");
    }
}

/* ==========================================
   READ COMMUNICATION STATE
========================================== */

static bool read_communication_state(bool *connected)
{
    char buffer[INPUT_SIZE];

    while (1)
    {
        if (!read_input(
                "Communication (1 = Connected, 0 = Disconnected): ",
                buffer, sizeof(buffer)))
            return false;

        if (strcmp(buffer, "1") == 0)
        {
            *connected = true;
            return true;
        }

        if (strcmp(buffer, "0") == 0)
        {
            *connected = false;
            return true;
        }

        printf("[ERROR] Enter 1 or 0.\n");
    }
}

/* ==========================================
   INITIALIZE ALL MODULES
========================================== */

static void initialize_console(void)
{
    printf("\n========== SYSTEM INITIALIZATION ==========\n");

    system_status_init();
    status_register_init();
    fault_logger_init();
    fault_detection_init();
    recovery_manager_init();

    /* Set initial system power flag */
    status_register_set(STATUS_POWER);

    /* Mark system as ready */
    system_status_set(SYSTEM_READY);

    printf("System Status       : INITIALIZED\n");
    printf("Status Register     : INITIALIZED\n");
    printf("Fault Logger        : INITIALIZED\n");
    printf("Fault Detection     : INITIALIZED\n");
    printf("Recovery Manager    : INITIALIZED\n");

    printf("-------------------------------------------\n");
    printf("System Initialization : SUCCESS\n");
    printf("===========================================\n");
}

/* ==========================================
   DISPLAY COMMAND MENU
========================================== */

static void display_menu(void)
{
    printf("\n");
    printf("========================================\n");
    printf("         COMMAND INTERFACE\n");
    printf("========================================\n");

    printf("1. Display System Status\n");
    printf("2. Display Status Register\n");
    printf("3. Run Fault Diagnostics\n");
    printf("4. Display Fault History\n");
    printf("5. Manual System Recovery\n");
    printf("0. Exit Console\n");

    printf("----------------------------------------\n");
}

/* ==========================================
   RUN FAULT DIAGNOSTICS
========================================== */

static void run_diagnostics(void)
{
    SystemReadings readings;

    printf("\n========== SENSOR INPUT ==========\n");

    if (!read_float_value(
            "Temperature (C): ",
            &readings.temperature))
        return;

    if (!read_float_value(
            "Battery Voltage (V): ",
            &readings.battery_voltage))
        return;

    if (!read_motor_rpm(&readings.motor_rpm))
        return;

    if (!read_communication_state(
            &readings.communication_connected))
        return;

    printf("\n========== RUNNING DIAGNOSTICS ==========\n");

    fault_detection_run(readings);

    

    recovery_manager_auto_recover();

    printf("========================================\n");
}

/* ==========================================
   MAIN COMMAND INTERFACE
========================================== */

void command_interface_run(void)
{
    int choice = -1;

    printf("\n");
    printf("========================================\n");
    printf("     EMBEDDED DIAGNOSTIC CONSOLE\n");
    printf("========================================\n");

    /* Initialize all system modules */
    initialize_console();

    while (1)
    {
        display_menu();

        if (!read_choice(&choice))
        {
            printf("\nInput closed. Exiting console.\n");
            break;
        }

        switch (choice)
        {
            case 1:

                printf("\n========== SYSTEM STATUS ==========\n");

                system_status_display();

                break;

            case 2:

                printf("\n========== STATUS REGISTER ==========\n");

                status_register_display();

                break;

            case 3:

                run_diagnostics();

                break;

            case 4:

                printf("\n========== FAULT HISTORY ==========\n");

                fault_logger_display();

                break;

            case 5:

                printf("\n========== MANUAL SYSTEM RECOVERY ==========\n");

                recovery_manager_manual_recover();

                break;

            case 0:

                printf("\nShutting down diagnostic console...\n");
                printf("Goodbye!\n");

                return;

            default:

                printf("\n[ERROR] Unknown command. Try again.\n");

                break;
        }
    }
}
