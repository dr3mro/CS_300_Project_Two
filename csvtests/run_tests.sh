#!/bin/sh
# Usage: ./run_tests.sh path/to/ProjectTwo
# Runs each CSV in this folder: Load, Print list, Print 2 courses, Exit.
BIN="${1:-./ProjectTwo}"
cd "$(dirname "$0")" || exit 1
for f in *.csv; do
  first=$(head -1 "$f" | sed 's/^\xEF\xBB\xBF//' | cut -d, -f1 | tr -d '\r')
  echo "=================== $f ==================="
  printf '1\n2\n3\n%s\n3\nCSCI100\n9\n' "$first" | "$BIN" -f "$f" 2>&1 | grep -vE '^(Menu:|[1-9]\. )' | head -40
done
