#!/usr/bin/env bash
# Records what a benchmark run was measured with: git commit, compiler, CPU,
# kernel and the power settings in effect. See scripts/README.md.
#
#   scripts/sysinfo.sh [BUILD_DIR] > results/<run>/sysinfo.txt
set -euo pipefail

build_dir=${1:-build}
repo=$(cd "$(dirname "$0")/.." && pwd)

read_file() {  # print a file's content, or n/a when it is missing
  if [[ -r $1 ]]; then tr -d '\n' < "$1"; else printf 'n/a'; fi
}

summarise() {  # "value (count)" for every distinct value of a per-CPU sysfs file
  local files=(/sys/devices/system/cpu/cpu[0-9]*/cpufreq/"$1")
  if [[ -r ${files[0]} ]]; then
    cat "${files[@]}" | sort | uniq -c | awk '{printf "%s%s (%d CPUs)", sep, $2, $1; sep=", "}'
  else
    printf 'n/a'
  fi
}

compiler=$(sed -n 's/^CMAKE_CXX_COMPILER:[A-Z]*=//p' "$build_dir/CMakeCache.txt" 2>/dev/null || true)

echo "date:              $(date --iso-8601=seconds)"
echo "host:              $(hostname)"
echo "git commit:        $(git -C "$repo" rev-parse HEAD)"
if [[ -n $(git -C "$repo" status --porcelain --untracked-files=no) ]]; then
  echo "git tree:          MODIFIED (uncommitted changes to tracked files)"
else
  echo "git tree:          clean"
fi
echo "compiler:          ${compiler:-n/a}"
echo "compiler version:  $( [[ -n $compiler ]] && "$compiler" --version | head -n 1 || echo n/a)"
echo "cpu:               $(lscpu | sed -n 's/^Model name: *//p')"
echo "kernel:            $(uname -sr)"
echo "os:                $(. /etc/os-release && echo "$PRETTY_NAME")"
echo "platform profile:  $(read_file /sys/firmware/acpi/platform_profile)"
echo "governor:          $(summarise scaling_governor)"
echo "energy preference: $(summarise energy_performance_preference)"
echo "boost:             $(read_file /sys/devices/system/cpu/cpufreq/boost)"
echo "perf_event_paranoid: $(read_file /proc/sys/kernel/perf_event_paranoid)"
