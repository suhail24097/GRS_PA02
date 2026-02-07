#!/bin/bash

# =================================================
# A3 (Zero-Copy) perf commands
# Server MUST be running separately as:
# ./server_A3 9002 1024 8
# =================================================

# ---------- msg_size = 1024 ----------
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 1024 1
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 1024 2
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 1024 4
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 1024 8

# ---------- msg_size = 4096 ----------
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 4096 1
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 4096 2
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 4096 4
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 4096 8

# ---------- msg_size = 16384 ----------
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 16384 1
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 16384 2
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 16384 4
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 16384 8

# ---------- msg_size = 65536 ----------
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 65536 1
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 65536 2
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 65536 4
perf stat -e cycles,cache-references,cache-misses,context-switches ./client_A2 127.0.0.1 9002 10 65536 8
