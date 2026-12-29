#!/bin/sh
# ReQoning Wave Arena - dedicated server launcher (Linux)
#
# Edit the settings below (for example with: nano ~/RWA/runserver.sh),
# then start the server:  ~/RWA/runserver.sh
# Restart the server to apply changes. Type "quit" in the server console to stop.
#
# The server runs from this script's own folder, which holds the paks,
# baserwa/rwaserver.cfg and the logs. You can start it from any directory.
#
# Additional arguments on the command line are passed to the server last:
#   ~/RWA/runserver.sh +map ctf_compromise ctf
#   ~/RWA/runserver.sh +set net_port 27965
#
# make ded and make install install this file only if it is missing.
# They never overwrite your edited copy.
#
# ---- Where the normal server settings go ----
# Set the hostname, bots, bot_skill, logging, terminal colors and other
# game settings in baserwa/rwaserver.cfg (relative to this folder).
# Terminal colors are already on by default (ttycon_ansicolor 1).
#
# Priority at startup: default.cfg, baserwa/rwaserver.cfg and autoexec.cfg
# run first. Then the engine applies the +set options from this script and
# from the command line, which override those config files. If the same
# option is set more than once here or on the command line, the last one wins.

# ---- Settings ----

# UDP port for IPv4. Change to, for example, 27961 for a second server.
# A different value here overrides net_port in baserwa/rwaserver.cfg.
# Leave 27960 to use net_port from baserwa/rwaserver.cfg (normally 27960).
# This preserves a custom port you already set in that config.
# IPv6, if enabled, uses net_port6; set it in rwaserver.cfg or add
# +set net_port6 27961 to EXTRA_ARGS below.
NET_PORT="27960"

# First map and mode. Leave both empty to let the server's rotation choose
# the first map (server_rotation and the map pool in baserwa/rwaserver.cfg).
# Example: START_MAP="ctf_compromise" and START_MODE="ctf"
# START_MODE can be left empty to load the map without specifying a mode.
START_MAP=""
START_MODE=""

# Additional engine arguments, separated by spaces.
# Later +set options below override the options set above.
# Use these primarily for settings that can only be set at launch.
#
# Examples (replace the empty line below with one of these, or combine them):
#   EXTRA_ARGS="+set developer 1"
#       Print extra engine messages for troubleshooting.
#   EXTRA_ARGS="+set com_zoneMegs 16"
#       Set the engine's main memory zone size in MB (default 12).
#   EXTRA_ARGS="+set sv_master1 directory.ioquake3.org"
#       Set a master server at launch (sv_master1, sv_master2, sv_master3).
#   EXTRA_ARGS="+set net_port6 27961"
#       Set the IPv6 port for a second server using IPv6.
#   EXTRA_ARGS="+set net_socksEnabled 1 +set net_socksServer 192.0.2.1 +set net_socksPort 1080"
#       Use a SOCKS5 proxy.
#
# EXTRA_ARGS splits on whitespace and does not interpret quotes.
# For a temporary option, append it when starting the script instead.
EXTRA_ARGS=""

# ---- Running in the background ----
# tmux:   tmux new -s rwa
#         ~/RWA/runserver.sh
#         Detach with Ctrl+B, then D. Reattach with: tmux attach -t rwa
# screen: screen -S rwa ~/RWA/runserver.sh
#         Detach with Ctrl+A, then D. Reattach with: screen -r rwa

# ---- Launcher: no need to edit below this line ----

case "$NET_PORT" in
  "" | *[!0-9]* )
    echo "runserver.sh: NET_PORT must be a number from 1 to 65535." >&2
    exit 1
    ;;
esac
if [ "${#NET_PORT}" -gt 5 ] || [ "$NET_PORT" -lt 1 ] || [ "$NET_PORT" -gt 65535 ]; then
  echo "runserver.sh: NET_PORT must be a number from 1 to 65535." >&2
  exit 1
fi

if [ -n "$START_MODE" ] && [ -z "$START_MAP" ]; then
  echo "runserver.sh: START_MODE requires START_MAP to be set." >&2
  exit 1
fi

case "$0" in
  */*) SCRIPT_PATH="$0" ;;
  *) SCRIPT_PATH="./$0" ;;
esac
ROOT=$(CDPATH= cd -- "$(dirname -- "$SCRIPT_PATH")" && pwd -P) || exit 1
cd -- "$ROOT" || exit 1

if [ ! -x ./reqwa.ded.x64 ]; then
  echo "runserver.sh: $ROOT/reqwa.ded.x64 is missing or not executable." >&2
  exit 1
fi

# Remember how many arguments the caller supplied.
CALLER_COUNT=$#

# Only pass a port when it differs from the default, so an existing
# net_port setting in baserwa/rwaserver.cfg keeps working by default.
if [ "$NET_PORT" != "27960" ]; then
  set -- "$@" +set net_port "$NET_PORT"
fi

# Split EXTRA_ARGS on whitespace without expanding filename wildcards.
set -f
for ARG in $EXTRA_ARGS; do
  set -- "$@" "$ARG"
done
set +f

if [ -n "$START_MAP" ]; then
  if [ -n "$START_MODE" ]; then
    set -- "$@" +map "$START_MAP" "$START_MODE"
  else
    set -- "$@" +map "$START_MAP"
  fi
fi

# Move the caller's arguments to the end so they come last.
I=0
while [ "$I" -lt "$CALLER_COUNT" ]; do
  ARG="$1"
  shift
  set -- "$@" "$ARG"
  I=$((I + 1))
done

exec ./reqwa.ded.x64 +set fs_basepath "$ROOT" +set fs_homepath "$ROOT" "$@"
