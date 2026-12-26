#!/usr/bin/env bash
# Sweeps every kernel variant in the build over the sizes below, RUNS times
# each, pinned to one CPU. Writes results/<date>_<host>/bench.csv and
# sysinfo.txt. See scripts/README.md for how to prepare the benchmark host.
#
#   scripts/run_bench.sh                                  # the full sweep
#   scripts/run_bench.sh --out results/scratch/try1       # a trial run (ignored by git)
#
# Options (defaults in brackets):
#   --runs N      runs per configuration [10]
#   --cpu C       CPU to pin to with taskset [2]; CPU 0 handles more interrupts
#   --build DIR   build directory [build]
#   --out DIR     output directory [results/<YYYY-MM-DD>_<host>]
#   --sizes "..." input sizes in bytes [16 KB 256 KB 8 MB 64 MB 256 MB]
#   --kernels ".." only these kernels [every kernel in the build]
set -euo pipefail

repo=$(cd "$(dirname "$0")/.." && pwd)
runs=10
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
out=${out:-$repo/results/$(date +%F)_$(hostname -s)}
if [[ -e $out/bench.csv ]]; then
  echo "$out/bench.csv already exists; pass --out to write somewhere else" >&2
  exit 1
fi
mkdir -p "$out"

governor=$(cat /sys/devices/system/cpu/cpu"$cpu"/cpufreq/scaling_governor 2>/dev/null || echo unknown)
if [[ $governor != performance ]]; then
  echo "warning: CPU $cpu governor is '$governor', not 'performance'" >&2
  echo "         sudo cpupower frequency-set -g performance" >&2
fi

# Every kernel/variant pair in this build, optionally filtered by --kernels.
mapfile -t configs < <("$bin" --list | while read -r k v; do
  if [[ -z $kernels || " $kernels " == *" $k "* ]]; then echo "$k $v"; fi
done)
if [[ ${#configs[@]} -eq 0 ]]; then
  echo "no kernel variant matches; '$bin --list' shows what the build has" >&2
  exit 1
fi

"$repo/scripts/sysinfo.sh" "$build" > "$out/sysinfo.txt"
"$bin" --header > "$out/bench.csv"

total=$(( runs * ${#configs[@]} * $(wc -w <<< "$sizes") ))
done_count=0
# Runs are the outer loop, so a slow drift (heat, a background job) spreads
# over every configuration instead of landing on one.
for run in $(seq 1 "$runs"); do
  for cfg in "${configs[@]}"; do
    read -r k v <<< "$cfg"
    for bytes in $sizes; do
      # About 1 GiB of input per process, at least 5 reps: long enough to time
      # small sizes, short enough for DRAM sizes.
      reps=$(( (1 << 30) / bytes ))
      (( reps < 5 )) && reps=5
      taskset -c "$cpu" "$bin" --kernel "$k" --variant "$v" --bytes "$bytes" --reps "$reps" \
        >> "$out/bench.csv"
      done_count=$(( done_count + 1 ))
      printf '\r[%d/%d] run %d %s %s %s bytes   ' "$done_count" "$total" "$run" "$k" "$v" "$bytes" >&2
    done
  done
done
echo >&2
echo "wrote $out/bench.csv and $out/sysinfo.txt" >&2
