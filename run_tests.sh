#!/usr/bin/env bash
# ProjectTwo test script (macOS)
#  1. builds an ASan+UBSan binary and a plain binary with CMake
#  2. runs every CSV through several menu scripts under ASan/UBSan
#  3. runs every CSV under Apple's `leaks` tool
#  4. runs a few command-line edge cases
#
# Usage:  ./run_tests.sh [csv_dir]          (default: ./csvtests)
# Run it from the project folder (next to CMakeLists.txt).
# Exit code: 0 if everything passed, 1 otherwise.

set -u
export LC_ALL=C   # sort files the same way the program does (byte order)

CSV_DIR="${1:-csvtests}"
ASAN_BIN="${ASAN_BIN:-build-asan/ProjectTwo}"
LEAKS_BIN="${LEAKS_BIN:-build-leaks/ProjectTwo}"
LOG_DIR="test-logs"
TIMEOUT=60

PASS=0
FAIL=0
mkdir -p "$LOG_DIR"
rm -f "$LOG_DIR"/*.log

if [ ! -d "$CSV_DIR" ]; then
  echo "CSV folder not found: $CSV_DIR"
  exit 1
fi

# ---------- helpers ----------
# run a command with a time limit (macOS has no `timeout`)
limit() { perl -e 'alarm shift; exec @ARGV' "$TIMEOUT" "$@"; }

ok()   { PASS=$((PASS + 1)); printf "  \033[32mPASS\033[0m %s\n" "$1"; }
bad()  { FAIL=$((FAIL + 1)); printf "  \033[31mFAIL\033[0m %s  (log: %s)\n" "$1" "$2"; }

# sanitizer / crash patterns
ERR_PATTERN='ERROR: AddressSanitizer|runtime error|SUMMARY: |bad_optional_access|terminate called|Segmentation fault|Abort trap|Killed'

# check one run: $1=name  $2=log file  $3=exit code
check_run() {
  if grep -qE "$ERR_PATTERN" "$2" || [ "$3" -ge 128 ]; then
    bad "$1" "$2"
  else
    ok "$1"
  fi
}

# ---------- 1. build ----------
if [ "${SKIP_BUILD:-0}" != "1" ]; then
  echo "== Building"
  cmake -S . -B build-asan  -DENABLE_SANITIZERS=ON  >/dev/null || exit 1
  cmake --build build-asan  >/dev/null || { echo "ASan build failed"; exit 1; }
  cmake -S . -B build-leaks -DENABLE_SANITIZERS=OFF >/dev/null || exit 1
  cmake --build build-leaks >/dev/null || { echo "Leaks build failed"; exit 1; }
fi

export ASAN_OPTIONS="detect_stack_use_after_return=1:strict_string_checks=1"
export UBSAN_OPTIONS="print_stacktrace=1"

# list the CSV files in the same order the picker shows them
FILES=$(ls "$CSV_DIR" | grep '\.csv$' | sort)
COUNT=$(printf "%s\n" "$FILES" | grep -c .)
MANUAL=$((COUNT + 1))   # "Manually type the filename ..."
BACK=$((COUNT + 2))     # "Back"

# ---------- 2. ASan + UBSan ----------
echo "== ASan + UBSan ($COUNT files)"
i=0
for f in $FILES; do
  i=$((i + 1))
  base="${f%.csv}"

  # a) pick from the list, print list, search found + not found, exit
  log="$LOG_DIR/asan_${base}_picker.log"
  printf "1\n$i\n2\n3\nCSCI300\n3\nnope\n9\n" | limit "$ASAN_BIN" -p "$CSV_DIR" >"$log" 2>&1
  check_run "$f picker" "$log" $?

  # b) start with a valid file, then reload this one (tests freeing the old store)
  log="$LOG_DIR/asan_${base}_reload.log"
  printf "2\n1\ny\n$i\n2\n3\nCSCI200\n9\n" | limit "$ASAN_BIN" -p "$CSV_DIR" -f "$CSV_DIR/01_valid_original.csv" >"$log" 2>&1
  check_run "$f reload" "$log" $?

  # c) manual filename entry, then Back, then exit
  log="$LOG_DIR/asan_${base}_manual.log"
  printf "1\n$MANUAL\n$f\n1\ny\n$BACK\n2\n9\n" | limit "$ASAN_BIN" -p "$CSV_DIR" >"$log" 2>&1
  check_run "$f manual" "$log" $?

  # d) load the file directly with -f
  log="$LOG_DIR/asan_${base}_flag.log"
  printf "2\n3\nCSCI100\n9\n" | limit "$ASAN_BIN" -f "$CSV_DIR/$f" >"$log" 2>&1
  check_run "$f -f" "$log" $?
done

# ---------- 3. leaks ----------
if command -v leaks >/dev/null 2>&1; then
  echo "== leaks ($COUNT files)"
  i=0
  for f in $FILES; do
    i=$((i + 1))
    base="${f%.csv}"
    log="$LOG_DIR/leaks_${base}.log"
    printf "1\n$i\n2\n3\nCSCI300\n9\n" | leaks --atExit -- "$LEAKS_BIN" -p "$CSV_DIR" >"$log" 2>&1
    if grep -q " 0 leaks for 0 total leaked bytes" "$log"; then
      ok "$f leaks"
    else
      bad "$f leaks" "$log"
    fi
  done
else
  echo "== leaks: skipped (the leaks tool is only on macOS)"
fi

# ---------- 4. command-line edge cases ----------
echo "== Command line"
run_cli() {  # $1=name  $2=expected exit code  rest=arguments
  local name="$1" want="$2"; shift 2
  local log="$LOG_DIR/cli_${name}.log"
  printf "9\n" | limit "$ASAN_BIN" "$@" >"$log" 2>&1
  local got=$?
  if grep -qE "$ERR_PATTERN" "$log" || [ "$got" -ne "$want" ]; then
    bad "$name (exit $got, want $want)" "$log"
  else
    ok "$name"
  fi
}
run_cli help         0 -h
run_cli help_long    0 --help
run_cli no_args      0
run_cli f_missing    1 -f
run_cli f_not_found  1 -f does_not_exist.csv
run_cli p_missing    1 -p
run_cli p_not_dir    1 -p "$CSV_DIR/01_valid_original.csv"
run_cli unknown_arg  1 --bogus

# empty input (Ctrl-D right away) must exit cleanly
log="$LOG_DIR/cli_eof.log"
limit "$ASAN_BIN" -p "$CSV_DIR" </dev/null >"$log" 2>&1
check_run "eof" "$log" $?

# junk menu input
log="$LOG_DIR/cli_junk.log"
printf "abc\n-1\n99\n1 2\n\n9\n" | limit "$ASAN_BIN" >"$log" 2>&1
check_run "junk menu input" "$log" $?

# ---------- summary ----------
echo
echo "Passed: $PASS   Failed: $FAIL   (logs in $LOG_DIR/)"
[ "$FAIL" -eq 0 ]
