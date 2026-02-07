### PA02 – Network I/O Performance Analysis

Course: Graduate Systems (CSE638)
Roll No: MT24097
Student Name: Suhail Saifi

## Assignment Objective

To study the cost of data movement in network I/O by implementing and comparing:
A1: Two-copy socket communication
A2: One-copy optimized communication
A3: Zero-copy communication

and profiling system behavior using perf.

## Repository Contents
MT24097_PA02/
├── MT24097_Part_A1_Server.c
├── MT24097_Part_A1_Client.c
├── MT24097_Part_A2_Server.c
├── MT24097_Part_A2_Client.c
├── MT24097_Part_A3_Server.c
├── MT24097_Part_C_Run_Experiments.sh
├── MT24097_Part_C_Results.csv
├── plot_part_d.py
├── *.png (plots)
├── README.md

## Step 1: Clone Repository
git clone <github-repo-link>
cd MT24097_PA02

## Step 2: Compile Implementations
gcc -pthread MT24097_Part_A1_Server.c -o server_A1
gcc -pthread MT24097_Part_A1_Client.c -o client_A1

gcc -pthread MT24097_Part_A2_Server.c -o server_A2
gcc -pthread MT24097_Part_A2_Client.c -o client_A2

gcc -pthread MT24097_Part_A3_Server.c -o server_A3

## Step 3: Part A – Manual Execution
A1 – Two-Copy
./server_A1 9000 1024 8
./client_A1 127.0.0.1 9000 10 1024 4

A2 – One-Copy
./server_A2 9001 1024 8
./client_A2 127.0.0.1 9001 10 1024 4

A3 – Zero-Copy
./server_A3 9002 1024 8
./client_A2 127.0.0.1 9002 10 1024 4

## Step 4: Part B – Profiling with perf
Enable perf (once)
sudo sysctl -w kernel.perf_event_paranoid=1

Example profiling command
perf stat -e cycles,cache-misses,context-switches \
./client_A1 127.0.0.1 9000 10 1024 4


Profiling performed for:
Message sizes: 1024, 4096, 16384, 65536
Threads: 1, 2, 4, 8
Versions: A1, A2, A3

## Step 5: Part C – Automated Experiments
Make script executable
chmod +x MT24097_Part_C_Run_Experiments.sh

Run automation
./MT24097_Part_C_Run_Experiments.sh

Script functionality
Compiles all implementations
Runs all experiment combinations
Profiles using perf
Automatically stores results in CSV

Output
MT24097_Part_C_Results.csv
perf_outputs/*.txt

## Step 6: Part D – Plot Generation
python3 plot_part_d.py

## Generated plots
cycles_vs_threads_1024.png
cache_misses_vs_threads_1024.png
context_switches_vs_threads_1024.png
cycles_vs_msgsize_threads4.png

## Step 7: Part E – Report

The report includes:
Design explanation (A1, A2, A3)
Profiling methodology
Performance analysis
Plot interpretation
AI usage declaration

Declaration  - 
    All experiments performed on Linux
    No manual intervention required in Part C
    CSV and plots generated automatically
    Results analyzed in the report