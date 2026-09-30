#!/usr/bin/env bash
set -euo pipefail
ctest --test-dir build/debug --output-on-failure
