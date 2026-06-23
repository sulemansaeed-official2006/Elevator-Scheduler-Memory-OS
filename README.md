How to Run
Quick Setup Steps
Prerequisites
C++ compiler (g++ recommended)
Linux/Unix system or Windows with WSL
Pthread library (included in Linux)

Step 1: Clone the Repository
bash
git clone https://github.com/yourusername/Operating-Systems-Concepts.git
cd Operating-Systems-Concepts
Step 2: Compile Each Program
Part A - Elevator Simulation:
bash
g++ -pthread part-a-elevator-simulation.cpp -o elevator
./elevator

Part B - Hybrid Scheduling:
bash
g++ part-b-hybrid-scheduling.cpp -o scheduler
./scheduler

Part C - Memory Allocation:
bash
g++ part-c-last-fit-memory.cpp -o memory
./memory

Step 3: Provide Input
For Part A: No input required, runs automatically with 5 passengers
For Part B: Enter number of processes, arrival time, burst time, select algorithms
For Part C: Enter number of memory blocks, their sizes, processes and their sizes

Step 4: View Output
Part A: Shows passenger enter/exit messages with elevator occupancy
Part B: Displays table with WT, TAT, CT and performance metrics
Part C: Shows allocation table, memory usage, and unallocated processes

Alternative (Windows with Dev C++):
Open each .cpp file in Dev C++
Click Compile and Run
For Part A, ensure pthread support is enabled in compiler settings
