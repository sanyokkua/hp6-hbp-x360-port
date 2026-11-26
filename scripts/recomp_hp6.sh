#!/bin/sh
# Recompile game-hp6/files/default.xex into ppc-hp6/ (from the repo root).
set -e
mkdir -p ppc-hp6
tools/XenonRecomp/build/XenonRecomp/XenonRecomp config/hp6/hp6.toml tools/XenonRecomp/XenonUtils/ppc_context.h > game-hp6/survey/recomp.log 2>&1 || true
grep FATAL game-hp6/survey/recomp.log | sed -E 's/[0-9A-F]{8}/X/g' | sort | uniq -c | sort -rn | head
