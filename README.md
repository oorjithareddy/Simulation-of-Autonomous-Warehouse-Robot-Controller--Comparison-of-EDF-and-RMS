# Autonomous Warehouse Robot Controller (Simulated)
Real-Time Scheduling using RMS and EDF on STM32F446RE (Nucleo-64)

This project implements and compares two real-time scheduling algorithms — Rate Monotonic Scheduling (RMS) and Earliest Deadline First (EDF) — on the STM32F446RE microcontroller. The system simulates an autonomous warehouse robot controller, where each periodic task represents operations such as motion control, path planning, telemetry, and diagnostics.

The goal is to evaluate deadline adherence, CPU utilization, and task fairness. The scheduling mode can be switched in real time using the onboard button.

## Objectives
- Simulate multiple periodic real-time tasks on STM32.
- Implement RMS (fixed-priority) and EDF (dynamic-priority) scheduling.
- Allow runtime switching between modes via User Button (PC13).
- Measure CPU utilization and detect deadline misses.
- Compare theoretical and observed performance.

## Hardware and Software Requirements

| Component       | Description                                     |
|----------------|-------------------------------------------------|
| Microcontroller | STM32 Nucleo-F446RE (ARM Cortex-M4)            |
| Software        | Arduino IDE                                    |
| Language        | C / C++                                        |
| Peripherals     | LED (PA5), User Button (PC13), UART via USB    |

## Task Set

| Task         | Function                                   | Period (ms) | Execution Time (ms) | Deadline (ms) |
|--------------|---------------------------------------------|-------------|----------------------|----------------|
| Motion       | Motor control (LED toggle)                  | 1000        | 200                  | 1000           |
| Path Planning| Route computation                           | 2000        | 500                  | 2000           |
| Telemetry    | Send battery and position info via UART     | 5000        | 1000                 | 5000           |
| Diagnostics  | System health monitoring                    | 10000       | 1000                 | 10000          |

## Theoretical Utilization

| Scheduler | Utilization Rule                            | Result           | Status         |
|----------|----------------------------------------------|------------------|----------------|
| RMS      | Σ(Ci/Ti) ≤ n(2^(1/n)−1)                      | 75% ≤ 75.6%      | Schedulable    |
| EDF      | Σ(Ci/Ti) ≤ 1                                 | 75% ≤ 100%       | Schedulable    |

Both RMS and EDF guarantee schedulability for this task load.

## System Flow
1. Define task structure and timing parameters.
2. Initialize scheduler tables.
3. Select scheduling mode:
   - RMS: Shorter period = higher priority.
   - EDF: Closest deadline = higher priority.
4. Execute the highest priority ready task.
5. Track CPU usage and deadline misses.
6. Print periodic metrics via UART.
7. Switch scheduler mode with User Button (PC13).

## Runtime Behavior Summary

### RMS Mode
- Deterministic priority assignment based on task period.
- Motion task executes most frequently.
- Stable scheduling.

### EDF Mode
- Priorities update dynamically based on deadlines.
- All tasks receive fair CPU allocation.
- Better performance for variable workloads.

## Example Serial Output
```
RMS U = 75.00%, Bound = 75.68%
EDF Theoretical Utilization = 75.00%

Motion: Motor control update...
PathPlanning: Recalculating route...
Telemetry: Battery 98%, Position OK
Diagnostics: All systems normal

[Metrics] Mode: RMS | CPU: 76% | Deadline Misses: 0
Switched to mode: EDF
[Metrics] Mode: EDF | CPU: 73% | Deadline Misses: 0
```

## Mode Switching

| Action                     | Effect                                |
|---------------------------|----------------------------------------|
| Press User Button (PC13)  | Toggle between RMS and EDF modes       |
| LED Indicator             | Blinking rate changes with mode        |
| Serial Output             | Prints scheduler mode and metrics      |

## RMS vs EDF Comparison

| Metric           | RMS                        | EDF                         |
|------------------|----------------------------|-----------------------------|
| Priority Type    | Fixed                      | Dynamic                     |
| CPU Utilization  | 56–76%                     | 56–73%                      |
| Deadline Misses  | 0                          | 0                           |
| Task Fairness    | Moderate                   | High                        |
| Best Use Case    | Predictable workloads      | Adaptive/Dynamic workloads  |

## Team Members
- Oorjitha Reddy B (BL.EN.U4EAC22040)
- Chevuri Sri Bhavani (BL.EN.U4EAC22081)

## Faculty Supervisor
Dr. Chinthala Ramesh  
Department of Electronics and Communication Engineering  
Amrita School of Engineering, Bengaluru

## Outcome
This project demonstrates practical implementation and comparison of RMS and EDF scheduling on an embedded microcontroller platform, validating theoretical real-time scheduling principles.

## License
This project is intended for academic and educational use.
