# OSTEP Chapter 4: The Abstraction — The Process

## 1. What Is a Process?

- **Program:** Passive executable instructions and static data stored on disk.
- **Process:** Executing instance with memory, registers, resources and state.

### Example

```bash
g++ main.cpp -o program
./program
./program
```

Running the executable twice creates **two independent processes**.

- Same executable.
- Different PIDs.
- Separate execution states and virtual address spaces.

```cpp
getpid(); // Returns the current process ID
```

> **Remember:** A program is passive; a process is active.

---

## 2. CPU Virtualization

**Problem:** A single CPU core can execute only one instruction stream at a time. However, multiple programs need CPU time.

**Solution:** CPU virtualization

The OS rapidly switches between processes, giving each an opportunity to execute.

### Example

```text
Time ->
CPU: A A A | B B B | C C C | A A A
```

This is called **time sharing**.

- Makes multiple processes appear to execute simultaneously.
- Improves responsiveness and CPU utilization.
- Switching between processes introduces overhead.

### Concurrency vs. Parallelism

| Concurrency | Parallelism |
|---|---|
| Multiple tasks make progress over overlapping periods. | Multiple tasks execute simultaneously. |
| Possible on one CPU core. | Requires multiple processing resources. |

**Examples:**

- Single core switching between A and B = **concurrency**.
- Two cores executing A and B simultaneously = **parallelism**.

---

## 3. Time Sharing vs. Space Sharing

Two ways of sharing resources:

| Time Sharing | Space Sharing |
|---|---|
| Resource shared over time. | Resource divided into separate portions. |
| Example: CPU scheduling. | Example: Memory allocation. |
| Processes take turns. | Processes occupy different memory regions. |

> **Remember:** Time sharing divides access by time; space sharing divides access by space.

---

## 4. Mechanism vs. Policy

Two fundamental OS concepts:

- **Mechanism:** How something is performed.
- **Policy:** Which decision should be made.

### Example: CPU Scheduling

- **Policy** decides which process should execute next.
- **Mechanism** performs the context switch to that process.

> **Remember:** Policy decides; mechanism executes.

---

## 5. What Does a Process Contain?

A process consists of three major components:

1. **Memory (Address Space)**
2. **CPU Registers**
3. **I/O Resources**

### 5.1 Process Address Space

An **address space** is the set of virtual memory addresses available to a process.

Its major regions are:

| Memory Region | Purpose |
|---|---|
| **Stack** | Function calls, local variables, return addresses |
| **Heap** | Dynamic memory allocation (`new`, `malloc`) |
| **Static Data** | Global and static variables |
| **Code / Text** | Compiled machine instructions |

*Conceptual memory layout; actual virtual address layouts vary.*

#### A. Code / Text

- Contains program instructions.
- Typically mapped as read-only and executable.
- Example: Compiled instructions of `main()`.

#### B. Static Data

- Contains global and static variables.
- Initialized data generally goes into the **data segment**.
- Zero-initialized data generally goes into **BSS**.

```cpp
int global = 10;
static int count = 0;
```

#### C. Heap

- Used for dynamic memory allocation.
- Managed through an allocator.

```cpp
int* p = new int(42);
```

#### D. Stack

- Stores function-call-related information.
- Includes local variables, return addresses, and stack frames.

```cpp
void func() {
    int x = 10;
}
```

#### Stack vs. Heap

| Stack | Heap |
|---|---|
| Function-call storage | Dynamic allocation |
| Usually automatically managed | Managed through allocator/runtime |
| Typically fast allocation | Allocation cost varies |
| Usually tied to function lifetime | Can outlive function calls |

### 5.2 Virtual vs. Physical Addresses

- **Virtual address:** Address used by a process.
- **Physical address:** Actual location in RAM.
- **MMU:** Hardware that translates virtual addresses into physical addresses using page tables.

#### Example

```text
Process A: Virtual 0x1000 -> Physical 0x9000
Process B: Virtual 0x1000 -> Physical 0xF000
```

Both processes can use the same virtual address but access different physical memory.

**Purpose:** Memory isolation between processes.

### 5.3 CPU Registers

**Registers** are small, fast storage locations inside the CPU.

They hold values needed for immediate execution.

Important registers:

- **Program Counter (PC):** Holds the address of the next instruction.
- **Stack Pointer (SP):** Points to the current stack position.
- **Frame Pointer (FP):** Provides a reference point for a function's stack frame when used.

Other registers store general-purpose values, flags, and SIMD data.

#### Why Important?

The OS must preserve the necessary register state when switching processes so execution can resume correctly.

### 5.4 I/O State

Processes also maintain information about open files and other resources.

**File descriptor:** An integer used to identify an open file or I/O resource in Unix-like systems.

| Descriptor | Purpose |
|---|---|
| `0` | `stdin` |
| `1` | `stdout` |
| `2` | `stderr` |

#### Example

```cpp
write(1, "Hello\n", 6);
```

Writes data to standard output.

---

## 6. How Does a Program Become a Process?

When executing:

```bash
./program
```

The OS prepares the process environment.

### Main Steps

1. **Load executable:** Makes program code and data available in the address space.
2. **Create stack:** Prepares function-call storage and command-line arguments.
3. **Establish heap:** Provides dynamic memory allocation capability.
4. **Initialize I/O:** Establishes standard file descriptors and other resources.
5. **Start execution:** Transfers control to the executable's entry point.

### Typical Linux C++ Startup

```text
Executable
    ↓
_start
    ↓
C/C++ runtime initialization
    ↓
Global/static initialization
    ↓
main()
    ↓
Program execution
```

### Eager vs. Lazy Loading

- **Eager loading:** Load everything before execution.
- **Lazy loading:** Load memory pages when needed.

**Page fault:** Occurs when a memory access requires OS intervention, for example, because the required page is not currently resident.

A page fault is **not necessarily an error**.

**Performance connection:** Page faults can introduce latency, especially when storage I/O is required.

---

## 7. Three Fundamental Process States

A process moves between three basic states:

- **RUNNING:** Currently executing on CPU.
- **READY:** Can execute but waiting for CPU time.
- **BLOCKED:** Waiting for an external event, such as I/O completion.

### Process State Transitions

```text
Running → Ready     (When descheduled)
Running → Blocked   (When waiting)
Blocked → Ready     (When the event completes)
```

### Understand the Difference

| State | Meaning | Example |
|---|---|---|
| **Running** | Executing instructions | Performing calculations |
| **Ready** | Waiting for CPU | Another process is using CPU |
| **Blocked** | Waiting for an event | Waiting for disk or network I/O |

**Important:**

- Ready does **not** mean blocked.
- A blocked process cannot execute until its required event occurs.
- When I/O completes, a blocked process becomes **ready**, not necessarily running.

---

## 8. Scheduling and Descheduling

- **Scheduling:** Moving a process from Ready to Running.
- **Descheduling:** Moving a process from Running to Ready.

### Why Does the OS Need a Timer Interrupt?

A process might execute an infinite loop:

```cpp
while (true) {
    // Continuous computation
}
```

Without a way to regain CPU control, other processes might never execute.

The OS uses **hardware timer interrupts** to regain control.

### Basic Sequence

1. OS configures a timer.
2. Process executes.
3. Timer interrupt occurs.
4. CPU transfers control to the kernel.
5. OS decides whether to continue or switch processes.

> **Remember:** Timer interrupts allow the OS to regain CPU control.

---

## 9. CPU-Bound vs. I/O-Bound Processes

| CPU-Bound | I/O-Bound |
|---|---|
| Mostly performs computation. | Frequently waits for external operations. |
| Requires substantial CPU time. | Often spends time blocked. |
| Example: Compression, simulations. | Example: Network requests, file reading. |

### Why Is Blocking Useful?

When Process A waits for I/O, the OS can execute Process B instead of leaving the CPU idle.

### Example

```text
A running
   ↓
A requests disk I/O
   ↓
A becomes blocked
   ↓
B gets CPU
   ↓
I/O completes
   ↓
A becomes ready
```

This improves CPU utilization.

---

## 10. Process Control Block (PCB)

The OS maintains process information using kernel data structures.

A **Process Control Block (PCB)** is the conceptual record containing information about a process.

It includes:

- PID (process ID).
- Process state.
- Saved CPU registers.
- Memory-management information.
- Parent process information.
- Open files.
- Scheduling information.
- Kernel stack information.

### xv6 Process States

| State | Meaning |
|---|---|
| `UNUSED` | Process entry unused |
| `EMBRYO` | Process being created |
| `SLEEPING` | Blocked, waiting for an event |
| `RUNNABLE` | Ready to execute |
| `RUNNING` | Currently executing |
| `ZOMBIE` | Exited but not yet reaped |

### Important xv6 Fields

- `pid`: Process ID.
- `parent`: Parent process.
- `state`: Current process state.
- `ofile`: Open files.
- `cwd`: Current working directory.
- `context`: Saved execution context.
- `kstack`: Kernel stack.
- `tf`: Trap frame.

**Important:** `context` and `trapframe` represent different parts of the execution-state machinery.

---

## 11. Context Switching

**Context switch:** The process of saving one execution context and restoring another.

### Example

```text
Process A running
       ↓
Save A's CPU state
       ↓
Store A's context
       ↓
Restore B's context
       ↓
Process B running
```

When A runs again, its saved state is restored.

This preserves its execution progress.

### Why Is Context Switching Necessary?

Without saving the necessary state, a process could resume from the wrong instruction or use incorrect register values.

### Context-Switching Costs

- Saving and restoring registers.
- Kernel and scheduler execution.
- Cache disruption.
- Possible TLB effects.
- Scheduling overhead.

**Important:** A context switch does **not** automatically flush all CPU caches.

### C++ Performance Connection

Excessive context switching can increase latency.

Reduce unnecessary switching by:

- Avoiding excessive thread wakeups.
- Reducing synchronization contention.
- Batching work.
- Maintaining cache locality.

---

## 12. Process API

The main process operations are:

| Operation | Purpose | Unix/Linux Example |
|---|---|---|
| Create | Create a process | `fork()` |
| Destroy | Request termination | `kill()` |
| Wait | Wait for child termination | `waitpid()` |
| Control | Control process execution | Signals |
| Status | Inspect process information | `ps`, `/proc` |

### 12.1 Process Creation - `fork()`

Creates a child process.

```cpp
pid_t pid = fork();

if (pid == 0) {
    // Child process
}
else if (pid > 0) {
    // Parent process
}
else {
    // Creation failed
}
```

**Return values:**

- `0`: Child process.
- Positive value: Parent receives child's PID.
- `-1`: Failure.

Both processes continue execution after `fork()`.

Linux commonly uses **copy-on-write** to avoid immediately copying all memory pages.

### 12.2 Process Termination - `kill()`

Sends a signal to a process.

```cpp
kill(pid, SIGTERM);
```

- `SIGTERM`: Requests termination.
- `SIGKILL`: Forcefully terminates; cannot be caught or ignored.

### 12.3 Waiting - `wait()` / `waitpid()`

Allows a parent to wait for a child to terminate and collect its status.

```cpp
int status;
waitpid(pid, &status, 0);
```

Useful for checking whether a child succeeded or failed.

---

## 13. Zombie Process

**Zombie:** A process that has finished execution but whose termination status has not yet been collected by its parent.

### Lifecycle

```text
Child running
     ↓
Child exits
     ↓
Zombie
     ↓
Parent calls wait()
     ↓
Process entry cleaned up
```

### Important Points

- A zombie does not execute instructions.
- It does not consume CPU time.
- It temporarily occupies kernel bookkeeping.
- It is removed after its termination status is collected.

> **Remember:** Zombie = exited process waiting to be reaped.

---

## 14. Exit Codes

A process communicates its termination result using an **exit code**.

- `0` = Success.
- Nonzero = Failure or another condition.

### Example

```cpp
int main() {
    return 0;
}
```

A parent can retrieve the exit status using `waitpid()`.

**Example:** A build system checks the compiler's exit code to determine whether compilation succeeded.
