#!/usr/bin/env bash
set -euo pipefail

if [[ $# -eq 0 ]]; then
  set -- demo
fi

if [[ "$1" == -* ]]; then
  exec /opt/timetracker/bin/TimeTrackerCli "$@"
fi

case "$1" in
  tests)
    shift
    exec /usr/local/bin/timetracker-run-tests "$@"
    ;;
  gui)
    shift
    exec /opt/timetracker/bin/TimeTrackerQt "$@"
    ;;
  demo|scenario|list|stats|report|export-pdf)
    exec /opt/timetracker/bin/TimeTrackerCli "$@"
    ;;
  *)
    exec "$@"
    ;;
esac
