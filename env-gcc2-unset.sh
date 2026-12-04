#!/bin/sh
# env-gcc2-unset.sh -- source this to restore host compiler env:
#   . ./env-gcc2-unset.sh

if [ -z "$_CPCAX_ENV_ACTIVE" ]; then
    echo "GCC 2.95.2 environment is not currently active."
    return 0 2>/dev/null || exit 0
fi

export PATH="$_OLD_PATH"

if [ -n "$_OLD_LD_LIBRARY_PATH" ]; then
    export LD_LIBRARY_PATH="$_OLD_LD_LIBRARY_PATH"
else
    unset LD_LIBRARY_PATH
fi

if [ -n "$_OLD_CC" ]; then
    export CC="$_OLD_CC"
else
    unset CC
fi

unset GCC2_HOME GCCLIBDIR GCC_EXEC_PREFIX COMPILER_PATH LIBRARY_PATH C_INCLUDE_PATH CPLUS_INCLUDE_PATH
unset _OLD_PATH _OLD_LD_LIBRARY_PATH _OLD_CC _CPCAX_ENV_ACTIVE

echo "Host environment restored. |-|"

