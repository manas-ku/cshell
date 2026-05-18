# Underlying Concepts Tutorial - Operating Systems & Systems Programming

This document explains the fundamental concepts used in building the shell, from basic to advanced.

## Table of Contents
1. [Operating System Fundamentals](#operating-system-fundamentals)
2. [Process Management](#process-management)
3. [Inter-Process Communication](#inter-process-communication)
4. [File Systems and I/O](#file-systems-and-io)
5. [Memory Management](#memory-management)
6. [System Calls vs Library Functions](#system-calls-vs-library-functions)
7. [Windows vs Unix/Linux](#windows-vs-unixlinux)

---

## Operating System Fundamentals

### What is an Operating System?

An OS is software that manages computer hardware and provides services to applications. It acts as an intermediary between users/applications and hardware.

**Key Responsibilities**:
1. **Process Management**: Creating, scheduling, and terminating processes
2. **Memory Management**: Allocating and deallocating memory
3. **File System Management**: Organizing and accessing files
4. **I/O Management**: Handling input/output devices
5. **Security**: Protecting resources and data

### Kernel vs User Space

**Kernel Space**:
- Core of the OS
- Has direct hardware access
- Privileged mode (Ring 0 on x86)
- Executes system calls

**User Space**:
- Where applications run
- Limited privileges (Ring 3 on x86)
- Cannot directly access hardware
- Must request services from kernel

**Your Shell**: Runs in user space, requests kernel services via system calls.

### System Calls

**Definition**: Interface between user programs and kernel.

**How it works**:
1. Application calls a function (like `CreateProcessA`)
2. Function triggers a software interrupt
3. CPU switches to kernel mode
4. Kernel executes the requested operation
5. Result returned to user space
6. CPU switches back to user mode

**Example in your shell**:
```cpp
SetCurrentDirectoryA("C:\\Users");  // User space call
// Internally:
// 1. Switches to kernel mode
// 2. Kernel validates path
// 3. Updates process's current directory
// 4. Returns to user space
```

---

## Process Management

### What is a Process?

**Definition**: A program in execution. It's an instance of a running program with its own:
- Memory space (code, data, heap, stack)
- CPU state (registers, program counter)
- Open file handles
- Environment variables
- Working directory

**Process vs Program**:
- **Program**: Static code on disk (executable file)
- **Process**: Dynamic instance in memory

**Example**: You can run `notepad.exe` (program) multiple times, creating multiple processes.

### Process States

```
┌─────────┐
│   New   │ ← Process being created
└────┬────┘
     ↓
┌─────────┐
│  Ready  │ ← Waiting for CPU
└────┬────┘
     ↓
┌─────────┐
│ Running │ ← Executing on CPU
└────┬────┘
     ↓
┌─────────┐
│ Waiting │ ← Waiting for I/O or event
└────┬────┘
     ↓
┌─────────┐
│Terminated│ ← Finished execution
└─────────┘
```

### Process Creation

**Unix/Linux (fork + exec)**:
```c
pid_t pid = fork();  // Create copy of current process
if (pid == 0) {
    // Child process
    exec("/bin/ls");  // Replace with new program
} else {
    // Parent process
    wait(NULL);  // Wait for child
}
```

**Windows (CreateProcess)**:
```cpp
CreateProcessA(NULL, "ls.exe", ...);  // Create and load in one step
WaitForSingleObject(hProcess, INFINITE);  // Wait for child
```

**Key Difference**:
- **Unix**: fork() duplicates process, exec() replaces it
- **Windows**: CreateProcess() does both in one call

### Process Control Block (PCB)

**What is it?**: Data structure maintained by OS for each process.

**Contains**:
- Process ID (PID)
- Process state (running, waiting, etc.)
- Program counter (next instruction)
- CPU registers
- Memory management info
- Open file handles
- Scheduling info (priority, CPU time)

**In your shell**: When you create a process, Windows creates a PCB for it.

### Process Hierarchy

**Unix/Linux**: Tree structure
```
init (PID 1)
├── shell (PID 100)
│   ├── ls (PID 200)
│   └── grep (PID 201)
└── ...
```

**Windows**: Flat structure (no parent-child relationship enforced)

**In your shell**: You create child processes, but Windows doesn't enforce hierarchy.

---

## Inter-Process Communication (IPC)

### Why IPC?

Processes run in isolated memory spaces (for security and stability). IPC allows them to communicate and coordinate.

### IPC Mechanisms

#### 1. Pipes

**Definition**: Unidirectional data channel connecting two processes.

**Types**:
- **Anonymous Pipes**: No name, used between related processes (parent-child)
- **Named Pipes**: Have a name, can be used between unrelated processes

**Your Shell Uses**: Anonymous pipes for command chaining.

**How it works**:
```
Process A                    Process B
┌─────────┐                 ┌─────────┐
│ stdout  │───┐         ┌──→│  stdin  │
└─────────┘   │         │   └─────────┘
              ↓         ↑
         ┌─────────────────┐
         │  Pipe (Buffer)  │
         └─────────────────┘
```

**Implementation**:
```cpp
HANDLE hRead, hWrite;
CreatePipe(&hRead, &hWrite, &sa, 0);

// Process A writes to hWrite
// Process B reads from hRead
```

**Key Properties**:
- **FIFO**: First In, First Out
- **Blocking**: Read blocks if empty, write blocks if full
- **EOF**: When all write handles closed, read gets EOF

**Example**: `ls | grep txt`
1. Create pipe
2. ls writes to pipe
3. grep reads from pipe
4. ls closes write end
5. grep sees EOF and terminates

#### 2. Shared Memory

**Definition**: Multiple processes map same memory region.

**Pros**: Fast (no copying)
**Cons**: Requires synchronization (mutexes, semaphores)

**Not used in your shell**, but common in high-performance applications.

#### 3. Message Queues

**Definition**: Processes send/receive messages through a queue.

**Pros**: Structured communication
**Cons**: Overhead of message copying

#### 4. Sockets

**Definition**: Communication endpoint (local or network).

**Used for**: Network communication, local IPC

#### 5. Signals (Unix) / Events (Windows)

**Definition**: Asynchronous notifications.

**Example**: Ctrl+C sends SIGINT to process.

### Pipe Deep Dive

**Buffer Size**: Typically 4KB-64KB (OS-dependent)

**Blocking Behavior**:
```cpp
// Writer
write(pipe, data, 100KB);  // Blocks if buffer full

// Reader
read(pipe, buffer, size);  // Blocks if buffer empty
```

**Deadlock Scenario**:
```
Parent keeps write handle open
    ↓
Child reads from pipe
    ↓
Child waits for EOF (never comes)
    ↓
DEADLOCK!
```

**Solution**: Parent must close write handle after child creation.

**In your shell**:
```cpp
CreateProcessA(...);  // Child inherits handles
CloseHandle(hWritePipe);  // Parent closes write end
```

---

## File Systems and I/O

### File Descriptors (Unix) / Handles (Windows)

**Definition**: Integer/pointer representing an open file or I/O resource.

**Standard Descriptors/Handles**:
- **0 / STD_INPUT_HANDLE**: stdin
- **1 / STD_OUTPUT_HANDLE**: stdout
- **2 / STD_ERROR_HANDLE**: stderr

**In your shell**:
```cpp
HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
```

### File Operations

**Open**:
```cpp
HANDLE hFile = CreateFileA(
    "file.txt",           // Filename
    GENERIC_READ,         // Access mode
    FILE_SHARE_READ,      // Share mode
    NULL,                 // Security
    OPEN_EXISTING,        // Creation disposition
    FILE_ATTRIBUTE_NORMAL,// Attributes
    NULL                  // Template
);
```

**Read**:
```cpp
char buffer[1024];
DWORD bytesRead;
ReadFile(hFile, buffer, sizeof(buffer), &bytesRead, NULL);
```

**Write**:
```cpp
DWORD bytesWritten;
WriteFile(hFile, data, dataSize, &bytesWritten, NULL);
```

**Close**:
```cpp
CloseHandle(hFile);
```

### I/O Redirection

**Concept**: Change where a process reads input or writes output.

**Standard Setup**:
```
Process
├── stdin  → Keyboard
├── stdout → Screen
└── stderr → Screen
```

**With Redirection** (`cat < input.txt > output.txt`):
```
Process
├── stdin  → input.txt
├── stdout → output.txt
└── stderr → Screen
```

**Implementation**:
```cpp
// Redirect stdout to file
HANDLE hFile = CreateFileA("output.txt", GENERIC_WRITE, ...);
si.hStdOutput = hFile;
CreateProcessA(..., &si, ...);
```

**Key Insight**: Process doesn't know it's redirected. It just reads from stdin and writes to stdout as normal.

### Buffering

**Why Buffer?**: Disk I/O is slow. Buffering reduces system calls.

**Types**:
1. **Unbuffered**: Every read/write is a system call
2. **Line Buffered**: Flush on newline (stdout to terminal)
3. **Fully Buffered**: Flush when buffer full (file I/O)

**In your shell**:
```cpp
char buffer[4096];  // Read 4KB at a time
ReadFile(hFile, buffer, sizeof(buffer), &bytesRead, NULL);
```

### File System Hierarchy

**Windows**:
```
C:\
├── Users\
│   └── manas\
│       └── cshell\
├── Program Files\
└── Windows\
```

**Unix/Linux**:
```
/
├── home/
│   └── manas/
├── usr/
└── etc/
```

**Current Working Directory**: Each process has a CWD.

**In your shell**:
```cpp
GetCurrentDirectoryA(buffer, size);  // Get CWD
SetCurrentDirectoryA("C:\\Users");   // Change CWD
```

---

## Memory Management

### Virtual Memory

**Concept**: Each process has its own virtual address space, mapped to physical RAM by OS.

**Benefits**:
1. **Isolation**: Processes can't access each other's memory
2. **Simplicity**: Process sees contiguous memory
3. **More memory**: Can use disk as "virtual RAM" (paging)

**Address Space Layout** (typical):
```
High Address
┌──────────────┐
│    Kernel    │ ← Kernel space (inaccessible from user mode)
├──────────────┤
│    Stack     │ ← Grows downward, local variables
│      ↓       │
│              │
│      ↑       │
│    Heap      │ ← Grows upward, dynamic allocation
├──────────────┤
│    Data      │ ← Global/static variables
├──────────────┤
│    Code      │ ← Program instructions
└──────────────┘
Low Address
```

### Memory Allocation

**Stack Allocation**:
```cpp
void function() {
    int x = 10;  // Allocated on stack
    // Automatically freed when function returns
}
```

**Heap Allocation**:
```cpp
char* buffer = new char[1024];  // Allocated on heap
// Must manually free
delete[] buffer;
```

**In your shell**:
```cpp
std::string command;  // Stack
std::vector<std::string> history;  // Vector on stack, data on heap
```

### Memory Leaks

**Definition**: Allocated memory that's never freed.

**Example**:
```cpp
void leak() {
    char* buffer = new char[1024];
    // Forgot to delete[]
    return;  // Memory leaked!
}
```

**In your shell**: Handles are like memory - must be closed to avoid leaks.

```cpp
HANDLE hPipe = CreatePipe(...);
// Use pipe
CloseHandle(hPipe);  // Must close!
```

### Copy-on-Write (COW)

**Unix fork() optimization**:
1. fork() creates child process
2. Child shares parent's memory pages (read-only)
3. When either writes to a page, OS makes a copy

**Benefit**: Fast fork() - no immediate copying.

**Windows**: Doesn't use COW for CreateProcess (creates new address space).

---

## System Calls vs Library Functions

### System Calls

**Definition**: Request to kernel for privileged operation.

**Examples**:
- `CreateProcessA`: Create process
- `ReadFile`: Read from file
- `SetCurrentDirectoryA`: Change directory

**Characteristics**:
- **Expensive**: Context switch to kernel mode
- **Privileged**: Can access hardware
- **Platform-specific**: Different on Windows/Linux

**How it works**:
```
User Program
    ↓
Library Function (wrapper)
    ↓
System Call Interface
    ↓
[Context Switch]
    ↓
Kernel
    ↓
Hardware
```

### Library Functions

**Definition**: User-space functions that may or may not use system calls.

**Examples**:
- `std::cout`: May buffer and eventually call WriteFile
- `std::string`: Pure user-space, no system calls
- `fopen`: Wrapper around CreateFile

**Characteristics**:
- **Fast**: No context switch (usually)
- **Portable**: Same API across platforms
- **Limited**: Can't do privileged operations

### Example: Reading a File

**Library Function** (`fread`):
```cpp
FILE* f = fopen("file.txt", "r");  // System call: CreateFile
char buffer[1024];
fread(buffer, 1, 1024, f);         // May use buffered data (no system call)
fread(buffer, 1, 1024, f);         // System call: ReadFile (if buffer empty)
fclose(f);                         // System call: CloseHandle
```

**Direct System Call**:
```cpp
HANDLE hFile = CreateFileA(...);  // System call
ReadFile(hFile, buffer, 1024, &bytesRead, NULL);  // System call
CloseHandle(hFile);                // System call
```

**Trade-off**:
- **Library**: Easier, portable, buffered (fewer system calls)
- **System Call**: More control, no buffering overhead

---

## Windows vs Unix/Linux

### Process Creation

| Feature | Unix/Linux | Windows |
|---------|------------|---------|
| **Function** | `fork()` + `exec()` | `CreateProcessA()` |
| **Mechanism** | Duplicate then replace | Create and load |
| **Memory** | Copy-on-write | New address space |
| **Return** | PID (int) | HANDLE |

### File Operations

| Feature | Unix/Linux | Windows |
|---------|------------|---------|
| **Open** | `open()` | `CreateFileA()` |
| **Read** | `read()` | `ReadFile()` |
| **Write** | `write()` | `WriteFile()` |
| **Close** | `close()` | `CloseHandle()` |
| **Descriptor** | int (0, 1, 2, ...) | HANDLE (pointer) |

### Pipes

| Feature | Unix/Linux | Windows |
|---------|------------|---------|
| **Create** | `pipe(int fd[2])` | `CreatePipe(...)` |
| **Type** | File descriptors | Handles |
| **Inheritance** | Automatic | Must set `bInheritHandle` |

### Directory Operations

| Feature | Unix/Linux | Windows |
|---------|------------|---------|
| **Get CWD** | `getcwd()` | `GetCurrentDirectoryA()` |
| **Set CWD** | `chdir()` | `SetCurrentDirectoryA()` |
| **List** | `opendir()`, `readdir()` | `FindFirstFileA()`, `FindNextFileA()` |

### Signals vs Events

| Feature | Unix/Linux | Windows |
|---------|------------|---------|
| **Mechanism** | Signals (SIGINT, SIGTERM) | Console events, WM_* messages |
| **Handler** | `signal()`, `sigaction()` | `SetConsoleCtrlHandler()` |
| **Example** | Ctrl+C sends SIGINT | Ctrl+C triggers CTRL_C_EVENT |

### Path Separators

| OS | Separator | Example |
|----|-----------|---------|
| **Unix/Linux** | `/` | `/home/user/file.txt` |
| **Windows** | `\` (or `/`) | `C:\Users\user\file.txt` |

### Case Sensitivity

| OS | File Names | Commands |
|----|------------|----------|
| **Unix/Linux** | Case-sensitive | Case-sensitive |
| **Windows** | Case-insensitive | Case-insensitive |

---

## Advanced Concepts

### Concurrency vs Parallelism

**Concurrency**: Multiple tasks making progress (may not be simultaneous).
```
Task A: ████░░░░████░░░░
Task B: ░░░░████░░░░████
Time:   ─────────────────→
```

**Parallelism**: Multiple tasks executing simultaneously.
```
Task A: ████████████████
Task B: ████████████████
Time:   ─────────────────→
```

**In your shell**: Multiple processes run concurrently (OS schedules them).

### Synchronization

**Problem**: Multiple processes accessing shared resource.

**Solutions**:
1. **Mutex**: Mutual exclusion lock
2. **Semaphore**: Counting lock
3. **Monitor**: High-level synchronization

**In your shell**: Pipes provide implicit synchronization (blocking I/O).

### Deadlock

**Definition**: Processes waiting for each other indefinitely.

**Example**:
```
Process A: Holds Resource 1, waits for Resource 2
Process B: Holds Resource 2, waits for Resource 1
→ DEADLOCK!
```

**In your shell**: Pipe deadlock if handles not closed properly.

**Prevention**: Always close unused pipe ends.

### Race Condition

**Definition**: Outcome depends on timing of events.

**Example**:
```cpp
// Two processes incrementing shared counter
int counter = 0;

// Process A:
counter++;  // Read, increment, write

// Process B:
counter++;  // Read, increment, write

// Expected: 2
// Possible: 1 (if both read 0 before either writes)
```

**In your shell**: Not an issue (processes don't share memory).

### Context Switch

**Definition**: OS saves state of one process and loads state of another.

**Steps**:
1. Save current process's registers, PC, etc. to PCB
2. Update process state
3. Select next process (scheduling)
4. Load next process's state from PCB
5. Resume execution

**Cost**: Expensive (microseconds), but necessary for multitasking.

### Scheduling Algorithms

**First-Come-First-Served (FCFS)**:
- Simple queue
- No preemption
- Can cause long waits

**Round Robin**:
- Each process gets time slice
- Fair, responsive
- Used by Windows and Linux

**Priority Scheduling**:
- Higher priority runs first
- Can cause starvation

**In your shell**: You don't control scheduling - OS does.

---

## Practical Exercises

### Exercise 1: Understanding Pipes

**Task**: Trace the execution of `cat file.txt | grep hello | wc -l`

**Solution**:
1. Shell creates pipe1 (cat → grep)
2. Shell creates pipe2 (grep → wc)
3. Shell starts cat with stdout = pipe1_write
4. Shell starts grep with stdin = pipe1_read, stdout = pipe2_write
5. Shell starts wc with stdin = pipe2_read
6. Shell closes pipe1_write, pipe2_write (in parent)
7. cat reads file, writes to pipe1
8. grep reads from pipe1, filters, writes to pipe2
9. wc reads from pipe2, counts lines, writes to stdout
10. cat finishes, closes pipe1_write
11. grep sees EOF on pipe1, finishes, closes pipe2_write
12. wc sees EOF on pipe2, finishes
13. Shell waits for all processes

### Exercise 2: Memory Layout

**Task**: Draw memory layout for this program:
```cpp
int global = 10;

int main() {
    int local = 20;
    int* heap = new int(30);
    return 0;
}
```

**Solution**:
```
┌──────────────┐
│    Stack     │
│  local = 20  │ ← Stack
├──────────────┤
│    Heap      │
│   *heap = 30 │ ← Heap
├──────────────┤
│    Data      │
│  global = 10 │ ← Data segment
├──────────────┤
│    Code      │
│  main() {...}│ ← Code segment
└──────────────┘
```

### Exercise 3: System Call Tracing

**Task**: List all system calls for: `echo Hello > output.txt`

**Solution**:
1. `CreateFileA("output.txt", GENERIC_WRITE, ...)` - Open file
2. `CreateProcessA("echo.exe Hello", ...)` - Create process
3. `WriteFile(hFile, "Hello\n", ...)` - Write to file (in child)
4. `CloseHandle(hFile)` - Close file (in child)
5. `WaitForSingleObject(hProcess, INFINITE)` - Wait for child
6. `CloseHandle(hProcess)` - Close process handle

---

## Further Reading

### Books
1. **"Operating System Concepts"** by Silberschatz, Galvin, Gagne
   - Comprehensive OS textbook
   - Covers all fundamental concepts

2. **"Advanced Programming in the UNIX Environment"** by Stevens
   - Deep dive into Unix system calls
   - Practical examples

3. **"Windows System Programming"** by Johnson Hart
   - Windows API in depth
   - Process, thread, IPC

### Online Resources
1. **MSDN Documentation**: Official Windows API docs
2. **man pages**: Unix/Linux system call documentation
3. **OSDev Wiki**: OS development resources

### Practice Projects
1. **Extend your shell**: Add more features
2. **Write a simple OS**: Learn from scratch
3. **Implement IPC**: Message queues, shared memory
4. **Build a file system**: Understand storage

---

## Summary

### Key Takeaways

1. **Operating System**: Manages hardware, provides services to applications

2. **Process**: Program in execution with its own memory and resources

3. **IPC**: Mechanisms for processes to communicate (pipes, shared memory, etc.)

4. **File I/O**: Reading/writing files through system calls

5. **Memory Management**: Virtual memory, stack vs heap, allocation

6. **System Calls**: Interface to kernel for privileged operations

7. **Windows vs Unix**: Different APIs, same concepts

### Concepts in Your Shell

| Concept | Where Used |
|---------|------------|
| **Process Creation** | `CreateProcessA()` in executor |
| **IPC (Pipes)** | `CreatePipe()` for command chaining |
| **File I/O** | `CreateFileA()`, `ReadFile()` in built-ins |
| **Memory Management** | `std::vector`, `std::string` |
| **System Calls** | All Windows API functions |
| **I/O Redirection** | Setting `hStdInput`, `hStdOutput` |

---

**Congratulations!** You now understand the fundamental concepts behind your shell and operating systems in general. This knowledge will serve you well in interviews and your career in systems programming.
