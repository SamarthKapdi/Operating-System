# Operating-System

This repository contains standalone C and C++ programs implementing common Operating Systems algorithms and IPC problems. Each file can be compiled independently with MinGW.

## Files

- FCFS (C/C++): FCFS CPU scheduling
- SJF (C/C++): Non-preemptive SJF scheduling
- SRTF (C): Preemptive SJF scheduling
- Priority (C/C++): Non-preemptive priority scheduling
- PriorityPreemptive (C): Preemptive priority scheduling
- RoundRobin (C/C++): Round Robin scheduling
- MLFQ (C): Two-level MLFQ (RR then FCFS)
- Compare_Scheduling (C/C++): Compare FCFS, SJF, Priority, RR
- ProducerConsumer_win (C): Producer–Consumer using Win32 threads + semaphores
- ReaderWriters_win (C): Readers–Writers (writers preference) on Windows
- DiningPhilosophers_win (C): Dining Philosophers with deadlock avoidance
- PageReplacement (C): FIFO, LRU, Optimal
- DiskScheduling (C): FCFS, SSTF, SCAN, C-SCAN
- Bankers (C): Banker's safety algorithm
- RPC_Server_win / RPC_Client_win (C): Simple TCP-based RPC (ADD a b)
- DeviceDriver_Serial_win (C): User-mode serial port example
- MemoryAllocation (C): First Fit, Best Fit, Worst Fit

## Build & Run

Use the VS Code task "C/C++: gcc.exe build active file" or compile manually:

```
# Examples (C)
gcc FCFS_CPU.c -o FCFS_CPU.exe
gcc RoundRobin_CPU.c -o RoundRobin_CPU.exe
gcc Compare_Scheduling.c -o Compare_Scheduling.exe
gcc PageReplacement.c -o PageReplacement.exe
gcc DiskScheduling.c -o DiskScheduling.exe
gcc Bankers.c -o Bankers.exe
gcc ProducerConsumer_win.c -o ProducerConsumer_win.exe
gcc ReaderWriters_win.c -o ReaderWriters_win.exe
gcc DiningPhilosophers_win.c -o DiningPhilosophers_win.exe
gcc RPC_Server_win.c -o RPC_Server_win.exe -lws2_32
gcc RPC_Client_win.c -o RPC_Client_win.exe -lws2_32
gcc SRTF_CPU.c -o SRTF_CPU.exe
gcc PriorityPreemptive_CPU.c -o PriorityPreemptive_CPU.exe
gcc MLFQ_CPU.c -o MLFQ_CPU.exe
gcc MemoryAllocation.c -o MemoryAllocation.exe

# Examples (C++)
g++ FCFS_CPU.cpp -o FCFS_CPU.exe
g++ SJF_CPU.cpp -o SJF_CPU.exe
g++ Priority_CPU.cpp -o Priority_CPU.exe
g++ RoundRobin_CPU.cpp -o RoundRobin_CPU.exe
g++ Compare_Scheduling.cpp -o Compare_Scheduling.exe
```

On Windows, Winsock programs require linking with `-lws2_32`.

If the compiler is not found, install MinGW and add `C:\MinGW\bin` to your PATH, or use the full path to the compiler binary.

## Usage

Each program prompts for minimal input and prints results. For RPC:

1. Run `RPC_Server_win.exe` in one terminal.
2. Run `RPC_Client_win.exe` in another to send `ADD 5 7` and print result.

For `DeviceDriver_Serial_win.c`, adjust the COM port (e.g., `\\.\COM3`) to match your device.
