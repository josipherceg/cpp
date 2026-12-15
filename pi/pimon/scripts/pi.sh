#!/usr/bin/env bash
# Edit on the Mac, build and run on the Pi.
#
#   scripts/pi.sh sync         copy changed files to the Pi
#   scripts/pi.sh build        sync + make on the Pi
#   scripts/pi.sh run [args]   build, then run pimon on the Pi (Ctrl+C stops)
#   scripts/pi.sh clean        make clean on the Pi
#   scripts/pi.sh shell        SSH into the project folder on the Pi
#
# Settings (environment variables): PI_HOST (default: pie, from ~/.ssh/config),
# REMOTE_DIR (default: pimon, relative to the home folder on the Pi).
set -euo pipefail

PI_HOST="${PI_HOST:-pie}"
REMOTE_DIR="${REMOTE_DIR:-pimon}"
LOCAL_DIR="$(cd "$(dirname "$0")/.." && pwd)"

cmd_sync() {
    ssh "$PI_HOST" "mkdir -p $REMOTE_DIR"
    rsync -az --delete --exclude-from="$LOCAL_DIR/.rsyncignore" "$LOCAL_DIR/" "$PI_HOST:$REMOTE_DIR/"
    echo "synced → $PI_HOST:~/$REMOTE_DIR"
}

cmd_build() { cmd_sync; ssh "$PI_HOST" "cd $REMOTE_DIR && make"; }
cmd_run()   { cmd_build; ssh -t "$PI_HOST" "cd $REMOTE_DIR && ./pimon $*"; }
cmd_clean() { ssh "$PI_HOST" "cd $REMOTE_DIR && make clean"; }
cmd_shell() { ssh -t "$PI_HOST" "cd $REMOTE_DIR && exec \$SHELL -l"; }

[[ $# -gt 0 ]] || { sed -n '2,11p' "$0" | sed 's/^# \{0,1\}//'; exit 1; }
cmd="$1"; shift
case "$cmd" in
    sync|build|run|clean|shell) "cmd_$cmd" "$@" ;;
    *) echo "pi.sh: unknown command '$cmd' (run without arguments for help)" >&2; exit 1 ;;
esac
