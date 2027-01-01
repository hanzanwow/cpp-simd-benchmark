#!/usr/bin/env bash
# Counts user-space instructions and cycles with perf for every kernel variant
# in the build, at the same sizes as run_bench.sh. Writes
# results/<date>_<host>/perf.csv. See scripts/README.md for the perf setup.
#
# perf counts the whole process, setup included (allocating and filling the
# inputs). So every configuration runs twice, with R and 2R reps: subtracting
# the two rows leaves the cost of R kernel calls alone. The analysis does the
# subtraction:
#   instructions per element = (instr(2R) - instr(R)) / (R * elements)
#   IPC                      = (instr(2R) - instr(R)) / (cycles(2R) - cycles(R))
#
#   scripts/run_perf.sh                              # the full sweep
#   scripts/run_perf.sh --out results/scratch/try1   # a trial run (ignored by git)
#
# Options (defaults in brackets):
#   --runs N      repeats of each R/2R pair [3]; the counts vary far less than times
#   --cpu C       CPU to pin to with taskset [2]
#   --build DIR   build directory [build]
#   --out DIR     output directory [results/<YYYY-MM-DD>_<host>], shared with run_bench.sh
#   --sizes "..." input sizes in bytes [16 KB 256 KB 8 MB 64 MB 256 MB]
#   --kernels ".." only these kernels [every kernel in the build]
set -euo pipefail

repo=$(cd "$(dirname "$0")/.." && pwd)
runs=3
cpu=2
build=build
out=""
sizes="16384 262144 8388608 67108864 268435456"
kernels=""

while [[ $# -gt 0 ]]; do
  case $1 in
    --runs)    runs=$2; shift 2 ;;
    --cpu)     cpu=$2; shift 2 ;;
    --build)   build=$2; shift 2 ;;
    --out)     out=$2; shift 2 ;;
    --sizes)   sizes=$2; shift 2 ;;
    --kernels) kernels=$2; shift 2 ;;
    *) echo "unknown option: $1 (see the comment at the top of $0)" >&2; exit 2 ;;
  esac
done

bin=$build/simdbench
if [[ ! -x $bin ]]; then
  echo "$bin not found: run 'cmake -B $build && cmake --build $build' first" >&2
  exit 1
fi
if ! command -v perf > /dev/null; then
  echo "perf not found: on Ubuntu, sudo apt install linux-tools-\$(uname -r)" >&2
  exit 1
fi
out=${out:-$repo/results/$(date +%F)_$(hostname -s)}
if [[ -e $out/perf.csv ]]; then
  echo "$out/perf.csv already exists; pass --out to write somewhere else" >&2
  exit 1
fi
mkdir -p "$out"

mapfile -t configs < <("$bin" --list | while read -r k v; do
  if [[ -z $kernels || " $kernels " == *" $k "* ]]; then echo "$k $v"; fi
done)
if [[ ${#configs[@]} -eq 0 ]]; then
  echo "no kernel variant matches; '$bin --list' shows what the build has" >&2
  exit 1
fi

# run_bench.sh writes sysinfo.txt too; write it here only if this run is on its own.
[[ -e $out/sysinfo.txt ]] || "$repo/scripts/sysinfo.sh" "$build" > "$out/sysinfo.txt"

tmp=$(mktemp)
trap 'rm -f "$tmp"' EXIT

# Prints "instructions,cycles" for one process, or fails if perf could not count.
count() {
  perf stat -x, -e instructions:u,cycles:u -o "$tmp" -- \
    taskset -c "$cpu" "$bin" "$@" > /dev/null
  awk -F, '
    $3 ~ /^instructions/ { ins = $1 }
    $3 ~ /^cycles/       { cyc = $1 }
    END {
      if (ins !~ /^[0-9]+$/ || cyc !~ /^[0-9]+$/) exit 1
      print ins "," cyc
    }' "$tmp"
}

echo "kernel,variant,bytes,reps,instructions,cycles" > "$out/perf.csv"
total=$(( runs * ${#configs[@]} * $(wc -w <<< "$sizes") ))
done_count=0
for run in $(seq 1 "$runs"); do
  for cfg in "${configs[@]}"; do
    read -r k v <<< "$cfg"
    for bytes in $sizes; do
      reps=$(( (1 << 30) / bytes ))
      (( reps < 5 )) && reps=5
      for r in "$reps" $(( 2 * reps )); do
        if ! counts=$(count --kernel "$k" --variant "$v" --bytes "$bytes" --reps "$r"); then
          echo >&2
          echo "perf could not count $k $v $bytes bytes: see $tmp, or check" >&2
          echo "kernel.perf_event_paranoid in scripts/README.md" >&2
          trap - EXIT
          exit 1
        fi
        echo "$k,$v,$bytes,$r,$counts" >> "$out/perf.csv"
      done
      done_count=$(( done_count + 1 ))
      printf '\r[%d/%d] run %d %s %s %s bytes   ' "$done_count" "$total" "$run" "$k" "$v" "$bytes" >&2
    done
  done
done
echo >&2
echo "wrote $out/perf.csv" >&2
