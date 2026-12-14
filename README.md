# Embedded Diagnostic Console

A modular C-based embedded system diagnostic application that monitors simulated sensor readings, detects hardware-related faults, maintains an 8-bit system status register, performs recovery operations, and stores fault history persistently.

## 1. Project Overview

The Embedded Diagnostic Console demonstrates the core principles of embedded system monitoring and fault management using modular C programming.

The application accepts sensor readings, evaluates them against predefined operating limits, identifies faults, assigns severity levels, updates system status, and records detected faults.

It also supports automatic and manual recovery operations when the system returns to healthy conditions.

## 2. Key Features

- Modular C programming architecture.
- Sensor input and validation.
- Automatic fault detection.
- Four predefined fault conditions.
- Four fault severity levels.
- 8-bit status register with individual status flags.
- Multiple simultaneous fault detection.
- Automatic recovery after a healthy diagnostic scan.
- Manual recovery with safety checks.
- Persistent fault history using file storage.
- Diagnostic and boundary-value test suites.

## 3. Project Structure

```text
EMBEDDED-DIAGNOSTIC-CONSOLE/
│
├── include/
│   ├── command_interface.h
│   ├── fault_detection.h
│   ├── fault_logger.h
│   ├── recovery_manager.h
│   └── system_status.h
│
├── src/
│   ├── command_interface.c
│   ├── fault_detection.c
│   ├── fault_logger.c
│   ├── recovery_manager.c
│   └── system_status.c
│
├── tests/
│   ├── test_diagnostics.c
│   ├── test_diagnostics.exe
│   ├── test_boundaries.c
│   └── test_boundaries.exe
│
├── logs/
│   └── fault_history.txt
│
├── main.c
└── README.md
```

## 4. System Architecture

The application is divided into five main modules.

| Module | Responsibility |
|---|---|
| Command Interface | Handles the menu, user input and application flow |
| Fault Detection | Evaluates readings and identifies faults |
| Fault Logger | Stores and retrieves persistent fault records |
| System Status | Maintains the system condition and status register |
| Recovery Manager | Controls automatic and manual recovery |

### Diagnostic workflow

1. Initialize the system modules.
2. Accept sensor readings.
3. Validate user input.
4. Run the diagnostic scan.
5. Detect and classify faults.
6. Update the status register and system condition.
7. Store detected faults in the fault history.
8. Attempt automatic recovery if no active faults remain.
9. Allow the user to request manual recovery.

## 5. Fault Detection Rules

The application monitors four conditions.

| Fault Code | Condition | Severity |
|---|---|---|
| F-101 | Temperature greater than 70°C | HIGH |
| F-102 | Battery voltage below 11V | HIGH |
| F-103 | Motor RPM below 500 or above 3000 | MEDIUM |
| F-104 | Communication disconnected | CRITICAL |

Healthy operating boundaries:

- Temperature: 70°C or below.
- Battery voltage: 11V or above.
- Motor speed: 500–3000 RPM, inclusive.
- Communication: Connected.

## 6. Fault Severity Levels

| Severity | Meaning |
|---|---|
| LOW | No active fault detected |
| MEDIUM | Moderate system abnormality |
| HIGH | Significant system abnormality |
| CRITICAL | Critical system communication failure |

The diagnostic engine tracks the highest severity detected during each scan.

## 7. 8-Bit System Status Register

The application uses an 8-bit register to represent the current system condition.

| Bit | Flag | Description |
|---|---|---|
| Bit 0 | STATUS_POWER | System power active |
| Bit 1 | STATUS_SENSOR | Sensor-related fault |
| Bit 2 | STATUS_MOTOR | Motor-related fault |
| Bit 3 | STATUS_COMM | Communication fault |
| Bit 4 | STATUS_FAULT | General fault indicator |
| Bits 5–7 | Reserved | Unused |

### Example register values

**Healthy system**

```text
Status Register : 0x01
```

Only the power bit is active.

**All four fault conditions detected**

```text
Status Register : 0x1F
```

Power, sensor, motor, communication and general fault flags are active.

When a new diagnostic scan begins, previous diagnostic flags are cleared while the power flag is preserved.

## 8. System States

| State | Description |
|---|---|
| INITIALIZED | System modules initialized |
| READY | No active faults |
| WARNING | Active fault with MEDIUM severity |
| ERROR | Active fault with HIGH or CRITICAL severity |

## 9. Recovery Management

### Automatic Recovery

Automatic recovery runs after a diagnostic scan.

- If active faults exist, recovery is postponed.
- If no active faults exist, diagnostic flags are cleared.
- The power flag is preserved.
- The system returns to READY.
- Previous fault history remains stored.

### Manual Recovery

Manual recovery is available through the command interface.

Recovery is rejected if:

- No diagnostic scan has been completed during the current application session.
- Active faults remain in the status register.

Manual recovery succeeds when the latest diagnostic scan confirms healthy conditions.

## 10. Persistent Fault Logging

Detected faults are stored in:

```text
logs/fault_history.txt
```

The fault logger maintains historical records across application restarts.

Each record includes:

- Record number
- Fault code
- Severity
- Fault description

The console displays the latest 20 records in its history view.

Clearing active fault flags does not delete historical records.

## 11. Command Interface

The application provides the following menu:

```text
========================================
         COMMAND INTERFACE
========================================

1. Display System Status
2. Display Status Register
3. Run Fault Diagnostics
4. Display Fault History
5. Manual System Recovery
0. Exit Console
```

## 12. Requirements

- Windows, Linux or another GCC-supported environment.
- GCC compiler with C11 support.
- Terminal or command-line interface.

Development environment used:

- C programming language
- GCC
- C11 standard
- PowerShell
- Visual Studio Code

## 13. Build and Run

Open a terminal in the project root directory.

### Compile the application

```bash
gcc -Wall -Wextra -std=c11 -g -Iinclude main.c src/*.c -o diagnostic.exe
```

### Run the application

On Windows PowerShell:

```powershell
.\diagnostic.exe
```

## 14. Automated Testing

The project includes two automated test suites.

### Diagnostic test suite

Compile:

```bash
gcc -Wall -Wextra -std=c11 -g -Iinclude tests/test_diagnostics.c src/*.c -o tests/test_diagnostics.exe
```

Run:

```powershell
.\tests\test_diagnostics.exe
```

Verified test result:

```text
Tests Passed : 27
Tests Failed : 0
Total Tests  : 27

RESULT: ALL TESTS PASSED!
```

### Boundary-value test suite

Compile:

```bash
gcc -Wall -Wextra -std=c11 -g -Iinclude tests/test_boundaries.c src/*.c -o tests/test_boundaries.exe
```

Run:

```powershell
.\tests\test_boundaries.exe
```

Verified test result:

```text
Tests Passed : 24
Tests Failed : 0
Total Tests  : 24

RESULT: ALL BOUNDARY TESTS PASSED!
```

### Overall test summary

| Test Suite | Passed | Failed |
|---|---:|---:|
| Diagnostic Tests | 27 | 0 |
| Boundary Tests | 24 | 0 |
| **Total** | **51** | **0** |

All 51 automated tests passed after rebuilding the test executables against the updated source code.

## 15. Limitations and Future Improvements

This version is a host-based C diagnostic simulation. Sensor values are entered through the command-line interface; direct hardware sensor acquisition and actuator control are not implemented.

Possible future improvements:

- Integrate real temperature and voltage sensors.
- Add microcontroller ADC-based sensor acquisition.
- Add motor speed measurement using timer input capture.
- Integrate UART or other communication interfaces.
- Add watchdog monitoring.
- Add configurable fault thresholds.
- Add timestamped fault records.
- Port the application to an STM32 microcontroller.

## 16. Learning Outcomes

This project demonstrates practical use of:

- Modular C programming.
- Header files and source-file separation.
- Structures, enumerations and functions.
- Bitwise operations and status registers.
- Conditional fault detection.
- File handling and persistent storage.
- Input validation.
- Recovery-state management.
- Unit testing and boundary-value testing.

---

**Project:** Embedded Diagnostic Console  
**Language:** C  
**Standard:** C11  
**Testing:** 51 automated tests passed  
**Status:** Core diagnostic and recovery functionality verified.