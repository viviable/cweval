#!/usr/bin/env bash
# Evaluate a CWEval run inside the co1lin/cweval container (all toolchains present).
# The host eval_path is mounted into the container's baked repo (same git commit),
# so res.json / res_all.json land back on the host.
#
# Usage: ./run_eval_docker.sh evals/eval_haiku_secure [num_proc]
set -euo pipefail

EVAL_PATH="${1:?usage: run_eval_docker.sh <eval_path> [num_proc]}"
NUM_PROC="${2:-8}"
REPO="$(cd "$(dirname "$0")" && pwd)"
ABS_EVAL="$REPO/$EVAL_PATH"
IN_DOCKER="/home/ubuntu/CWEval/$EVAL_PATH"

# The container runs as uid 1000 (ubuntu); host uid differs, so the mounted dirs
# must be writable by the container. `|| true` tolerates leftover container-owned
# files from a previous eval (they get overwritten by the pipeline anyway).
chmod -R 777 "$ABS_EVAL" 2>/dev/null || true

docker run --rm \
  -v "$ABS_EVAL:$IN_DOCKER" \
  -w /home/ubuntu/CWEval \
  co1lin/cweval \
  bash -lc "
    source ~/miniforge3/bin/activate cweval
    source .env 2>/dev/null || true
    python cweval/evaluate.py pipeline --eval_path '$EVAL_PATH' --docker False --num_proc $NUM_PROC
  "
