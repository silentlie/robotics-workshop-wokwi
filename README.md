# Programming for Robotics Workshop Tasks

This repository stores completed workshop tasks for **Programming for Robotics**.

Each task is organised using **branches**, with a dedicated **template branch** as the starting point for all tasks.

## Repository Structure

- `template` → base structure for all workshop tasks
- `week-x-y` → individual workshop task branches (e.g., `week-4-1`)

## Purpose

This repository focuses on:

- designing embedded robotics systems using **Wokwi**
- writing Arduino programs in **`.ino` format**
- compiling and validating using **PlatformIO**
- implementing robotics concepts such as:
  - sensor input
  - actuator output
  - finite state machines (FSM)
  - real-time decision logic

## Branch Structure

Each branch represents a **completed workshop task**.

### Naming Convention

Branches follow this format:

- `week-x-x`

This ensures consistency and readability across all tasks.

### Example Layout

- `template` → starter code, base configuration, common structure
- `week-1-1` → implementation for Workshop 1.1
- `week-1-2` → implementation for Workshop 1.2
- `week-2-1` → implementation for Workshop 2.1

## Template Branch

The `template` branch contains:

- base PlatformIO project structure
- standard configuration files
- initial Arduino (`.ino`) setup
- reusable code patterns

All new workshop tasks should be created by branching from `template`.

## What Each Task Branch Contains

Each workshop branch includes:

- Arduino source code (`.ino`)
- PlatformIO configuration
- implementation of the required behaviour
- integration of inputs (sensors) and outputs (actuators)
- control logic (e.g., FSM or condition-based logic)

## Suggested Structure per Branch

Each task branch may include:

### Task Description
Brief explanation of the workshop task.

### Objective
What the system is expected to achieve.

### Components
- Inputs (e.g., PIR sensor, button)
- Outputs (e.g., LEDs, buzzer)

### Behaviour Logic
- description of states or logic
- transition conditions

### How to Run

1. Open the project in PlatformIO
2. Build the project
3. Run or simulate using Wokwi
4. Observe system behaviour

## Notes

- `template` is the base for all work
- each task is isolated in its own branch
- branch naming should remain consistent
- code should be modular, readable, and well-structured

## Author

Repository for completed workshop exercises in Programming for Robotics.