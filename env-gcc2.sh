#!/bin/sh
# env-gcc2.sh -- source this to enable retro compiler env:
#   . ./env-gcc2.sh

# 1. Detect or ask for GCC2_HOME
if [ -z "$GCC2_HOME" ]; then
    # Default to current directory if pluto/ and bin/ are right here
    if [ -d "./pluto" ] && [ -d "./bin" ]; then
        GCC2_HOME="$(pwd)"
    else
        printf "GCC2_HOME is not set. Enter path to Cpcax directory [%s]: " "$(pwd)"
        read -r USER_GCC2_HOME
        GCC2_HOME="${USER_GCC2_HOME:-$(pwd)}"
    fi
fi

# Strip any trailing slash and verify the glass-box exists
GCC2_HOME="${GCC2_HOME%/}"
if [ ! -d "$GCC2_HOME/pluto" ] || [ ! -d "$GCC2_HOME/bin" ]; then
    echo "Error: Could not find bin/ and pluto/ inside '$GCC2_HOME'."
    echo "Please cd into Cpcax (and ensure the gcc2 tarball is unpacked), or set GCC2_HOME first."
    return 1 2>/dev/null || exit 1
fi

# 2. Save original host environment (only once, in case sourced twice)
if [ -z "$_CPCAX_ENV_ACTIVE" ]; then
    export _CPCAX_ENV_ACTIVE=1
    export _OLD_PATH="$PATH"
    export _OLD_LD_LIBRARY_PATH="$LD_LIBRARY_PATH"
    export _OLD_CC="$CC"
fi

# 3. Export retro GCC 2.95.2 & Cpcax environment
export GCC2_HOME
export GCCLIBDIR="$GCC2_HOME/lib/gcc-lib/i586-pc-linux-gnu/2.95.2"
export GCC_EXEC_PREFIX="$GCC2_HOME/lib/gcc-lib/"
export COMPILER_PATH="$GCCLIBDIR/"
export PATH="$GCC2_HOME/bin:$GCCLIBDIR:$PATH"

# Preserve any existing LD_LIBRARY_PATH while giving pluto/lib priority
if [ -n "$_OLD_LD_LIBRARY_PATH" ]; then
    export LD_LIBRARY_PATH="$GCC2_HOME/lib:$GCC2_HOME/pluto/usr/lib:$_OLD_LD_LIBRARY_PATH"
else
    export LD_LIBRARY_PATH="$GCC2_HOME/lib:$GCC2_HOME/pluto/usr/lib"
fi

export LIBRARY_PATH="$GCC2_HOME/lib:$GCC2_HOME/pluto/usr/lib:$COMPILER_PATH"
export C_INCLUDE_PATH="$GCCLIBDIR/include:$GCC2_HOME/include:$GCC2_HOME/pluto/usr/include"
export CPLUS_INCLUDE_PATH="$GCC2_HOME/include/g++-3:$C_INCLUDE_PATH"
export CC=gcc2

echo "GCC 2.95.2 environment activated (GCC2_HOME=$GCC2_HOME). |+|"

