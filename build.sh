#!/bin/sh
# Builds both plugins into dist/:
#   uvc.prx        no diagnostics at all (the one to use)
#   uvc_debug.prx  same code plus the logger, counters and traces
set -e
cd "$(dirname "$0")"
mkdir -p dist

make clean
make UVC_DEBUG=0
cp uvc.prx dist/uvc.prx

make clean
make UVC_DEBUG=1
cp uvc_debug.prx dist/uvc_debug.prx

make clean
echo "Built dist/uvc.prx and dist/uvc_debug.prx"
