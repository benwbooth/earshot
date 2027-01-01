#!/usr/bin/env bash
# Compatibility entry point for existing package jobs.
set -euo pipefail
root=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
exec python3 "$root/browser/build.py" "$@"
