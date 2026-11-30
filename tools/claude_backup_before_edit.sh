#!/bin/bash
# ELooper: back up the project once per Claude Code session, before the first change.
PROJ="${CLAUDE_PROJECT_DIR:-$HOME/Documents/ELooper}"
SID=$(/usr/bin/python3 -c 'import sys,json;print(json.load(sys.stdin).get("session_id","none"))' 2>/dev/null || echo none)
MARK="$PROJ/backups/.backup_session"
if [ -f "$MARK" ] && [ "$(cat "$MARK")" = "$SID" ]; then exit 0; fi
mkdir -p "$PROJ/backups/before_last_change"
/usr/bin/rsync -a --delete --exclude 'backups' --exclude 'build*' --exclude '.git' \
  "$PROJ/" "$PROJ/backups/before_last_change/" || { echo "ELooper backup FAILED" >&2; exit 0; }
echo "$SID" > "$MARK"
echo "ELooper backup saved to backups/before_last_change" >&2
exit 0
