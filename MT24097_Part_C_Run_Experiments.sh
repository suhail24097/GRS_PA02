#!/bin/bash
# Part C: Fully Automated Experiment Script
# Roll No: MT24097

DURATION=10
MSG_SIZES=(1024 4096 16384 65536)
THREADS=(1 2 4 8)

OUTDIR="perf_outputs"
CSV="MT24097_Part_C_Results.csv"

mkdir -p $OUTDIR
echo "version,msg_size,threads,cycles,cache_misses,context_switches" > $CSV

compile() {
  gcc -pthread MT24097_Part_A1_Server.c -o server_A1
  gcc -pthread MT24097_Part_A1_Client.c -o client_A1
  gcc -pthread MT24097_Part_A2_Server.c -o server_A2
  gcc -pthread MT24097_Part_A2_Client.c -o client_A2
  gcc -pthread MT24097_Part_A3_Server.c -o server_A3
}

run_perf() {
  VERSION=$1
  CLIENT=$2
  PORT=$3
  MSG=$4
  TH=$5

  OUTFILE=$OUTDIR/${VERSION}_msg${MSG}_th${TH}.txt

  perf stat -e cycles,cache-misses,context-switches \
    ./$CLIENT 127.0.0.1 $PORT $DURATION $MSG $TH \
    2> $OUTFILE

  CYCLES=$(grep " cycles" $OUTFILE | awk '{print $1}' | tr -d ',')
  MISSES=$(grep " cache-misses" $OUTFILE | awk '{print $1}' | tr -d ',')
  CTX=$(grep " context-switches" $OUTFILE | awk '{print $1}' | tr -d ',')

  echo "$VERSION,$MSG,$TH,$CYCLES,$MISSES,$CTX" >> $CSV
}

compile

# ---------------- A1 ----------------
./server_A1 9000 1024 8 &
PID=$!
sleep 2
for MSG in "${MSG_SIZES[@]}"; do
  for TH in "${THREADS[@]}"; do
    run_perf A1 client_A1 9000 $MSG $TH
  done
done
kill $PID
sleep 2

# ---------------- A2 ----------------
./server_A2 9001 1024 8 &
PID=$!
sleep 2
for MSG in "${MSG_SIZES[@]}"; do
  for TH in "${THREADS[@]}"; do
    run_perf A2 client_A2 9001 $MSG $TH
  done
done
kill $PID
sleep 2

# ---------------- A3 ----------------
./server_A3 9002 1024 8 &
PID=$!
sleep 2
for MSG in "${MSG_SIZES[@]}"; do
  for TH in "${THREADS[@]}"; do
    run_perf A3 client_A2 9002 $MSG $TH
  done
done
kill $PID

echo "Part C automation complete. CSV saved to $CSV"

#chmod +x MT24097_Part_C_Run_Experiments.sh
#./MT24097_Part_C_Run_Experiments.sh
#results in cat MT24097_Part_C_Results.csv
