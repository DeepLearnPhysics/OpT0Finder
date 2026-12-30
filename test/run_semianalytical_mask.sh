#!/usr/bin/env bash
# Run after sourcing configure.sh and building the standalone library.
set -euo pipefail
cd "${FMATCH_BASEDIR:?Source configure.sh first}"
"${FMATCH_CXX}" -O2 -DUSING_LARSOFT=0 $(root-config --cflags) \
    -I"$FMATCH_INCDIR" -Iflashmatch/Algorithms test/test_semianalytical_mask.cxx \
    -o "$FMATCH_BINDIR/test_semianalytical_mask" \
    -L"$FMATCH_LIBDIR" -lflashmatch $(root-config --libs) -lMinuit \
    $("$FMATCH_PYTHON_CONFIG" --embed --ldflags)
"$FMATCH_BINDIR/test_semianalytical_mask"

"${FMATCH_CXX}" -O2 $(root-config --cflags) -Iflashmatch/Algorithms \
    test/test_interpolation.cxx -o "$FMATCH_BINDIR/test_interpolation" \
    -L"$FMATCH_LIBDIR" -lflashmatch $(root-config --libs) -lMinuit \
    $("$FMATCH_PYTHON_CONFIG" --embed --ldflags)
"$FMATCH_BINDIR/test_interpolation"
