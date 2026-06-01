#!/usr/bin/env bash
set -euo pipefail

export QT_QPA_PLATFORM="${QT_QPA_PLATFORM:-offscreen}"

tests=(
  /opt/timetracker/tests/test_task
  /opt/timetracker/tests/test_taskmanager
  /opt/timetracker/tests/test_statistics
  /opt/timetracker/tests/test_reports
  /opt/timetracker/tests/test_authmanager
)

for test_binary in "${tests[@]}"; do
  echo "==> $(basename "$test_binary")"
  "$test_binary"
done
