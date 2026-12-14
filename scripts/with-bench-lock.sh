#!/usr/bin/env bash
# Run a command while holding the shared benchmark lock on the bench host, so
# only one person measures at a time: two runs at once skew both results.
#
#   scripts/with-bench-lock.sh make bench
#   BENCH_LOCK_WAIT=1 scripts/with-bench-lock.sh make bench   # queue instead of giving up
#
# The host owner creates the lock file once; see docs/remote-benchmark.md.
set -euo pipefail

LOCK="${BENCH_LOCK:-/srv/simd-bench/bench.lock}"
EX_BUSY=75 # EX_TEMPFAIL: try again later

# preflight runs once the lock is held, right before the benchmark starts.
# It decides whether the machine is fit to measure right now. To refuse the
# run, print the reason to stderr and return non-zero. To let it go ahead,
# return 0 (print a warning first if you like).
preflight() {
  # TODO: decide which conditions block a run and which only warn.
  return 0
}

if (( $# == 0 )); then
  echo "usage: $0 <command> [args...]" >&2
  exit 2
fi
# Already inside a locked run (e.g. `with-bench-lock.sh make bench` where the
# Makefile calls this script again): taking the lock a second time would
# conflict with ourselves, so just run the command.
if [[ "${BENCH_LOCK_HELD:-}" == "$LOCK" ]]; then
  exec "$@"
fi
if [[ ! -e "$LOCK" ]]; then
  echo "with-bench-lock: no lock file at $LOCK. Is this the shared bench host? (set BENCH_LOCK to override)" >&2
  exit 2
fi

exec 9<"$LOCK"
if ! flock -n 9; then
  holder="$(cat "$LOCK" 2>/dev/null || true)"
  echo "with-bench-lock: bench host busy: ${holder:-unknown holder}" >&2
  [[ "${BENCH_LOCK_WAIT:-0}" == 1 ]] || exit "$EX_BUSY"
  echo "with-bench-lock: waiting for the lock..." >&2
  flock 9
fi
export BENCH_LOCK_HELD="$LOCK"

# Leave a note for whoever finds the lock busy, and clear it when done. This
# needs group write on the lock file, and is skipped if the group membership
# hasn't taken effect yet (log out and back in once).
if { printf '%s since %s: %s\n' "$(id -un)" "$(date '+%F %T')" "$*" >"$LOCK"; } 2>/dev/null; then
  trap '{ : >"$LOCK"; } 2>/dev/null || true' EXIT
fi

preflight
"$@"
