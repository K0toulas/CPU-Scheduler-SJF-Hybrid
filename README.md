# CPU Scheduler: SJF-Hybrid

A modified CPU scheduling algorithm based on the **Shortest Job First (SJF)** principle, engineered for **higher system throughput** and improved fairness.

This project implements a custom scheduler within a simulated **Virtual Machine (VM)** environment, extending the standard SJF model by incorporating advanced heuristics to balance performance and task starvation. It was developed as a core assignment for the **Operating Systems (ECE318)** course.

---

##  Key Features & Implementation Details

### Hybrid SJF Logic

The core algorithm introduces a hybrid selection mechanism to choose the next task to run. The decision is based on one of two calculated values, configurable at compile time:

1.  **Exponentially Smoothed Expected Burst Time** (Pure SJF-like behavior).
2.  A **Goodness Value** that dynamically incorporates task waiting time to prevent starvation.

### Dual Scheduling Modes

The scheduler supports two distinct modes, toggled via a preprocessor define in `schedule.h`:

| Mode | Preprocessor Define | Logic | Priority |
| :--- | :--- | :--- | :--- |
| **Expected Burst Mode** | `EXP_BURST = 1` | Standard preemptive SJF. | Lowest `exp_burst_time`. |
| **Goodness Mode** | `EXP_BURST = 0` | Incorporates waiting time. | Highest **Goodness Value** (favors tasks with high turnaround latency). |

### Virtual Machine Integration

The scheduler, primarily implemented in `schedule.c`, directly interfaces with the VM's core functions (`context_switch`, `sched_clock`) and actively manages the **ready queue (`rq`)**.

---

## Task Structure Enhancements

The scheduling logic relies on custom fields added to the VM's standard `struct task_struct` (found in `schedule.h`) for prediction and state tracking:

| Field | Type | Description |
| :--- | :--- | :--- |
| `exp_burst_time` | `int` | Calculated using **aging/exponential smoothing** based on the previous burst. |
| `last_burst_time` | `int` | The duration of the task's most recent execution burst. |
| `waiting_in_rq` | `int` | The total time the task has spent waiting in the ready queue. |

---

##  Scheduler Operations and Functions

The scheduling logic is driven by specific VM events that trigger the main Finite State Machine (FSM) functions within `schedule.c`:

| VM Event | Scheduler Function | Description |
| :--- | :--- | :--- |
| **Timer Tick** | `scheduler_tick(p)` | Updates task state and sets `need_reschedule` if the current task needs to be preempted (Preemptive SJF). |
| **Block/Sleep** | `deactivate_task(p)` | Removes a task from the run queue and updates its burst/waiting metrics before blocking. |
| **Wakeup/New Task** | `activate_task(p)` and `wake_up_new_task(p)` | Inserts a task into the run queue and sets its initial `waiting_in_rq` time. |
| **Main Decision** | `schedule()` | The core function that calculates the metrics (burst or goodness) and calls `context_switch` to select the next task based on the configured mode. |

---

##  Build and Run Instructions

The project uses a standard C **Makefile** to compile the scheduler against the VM library (`libsched_vm.a`) and create the final executable, `sjf_sched`.

### 1. Clone the Repository
    ```bash
    git clone [(https://github.com/K0toulas/CPU-Scheduler-SJF-Hybrid)]
    cd sjf-hybrid-scheduler # (Assuming a suitable directory name)

### 2. Compile and Run 
    ```bash
    make
    # General Execution
    ./sjf_sched <profile_file>

    # Full Evaluation Suite
    ./run_profiles.sh
    ***Note the .conf files have to be in the same directory to run this script***
