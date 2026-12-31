#!/bin/bash
set -eu
cd "$(dirname "$0")"
if command -v mono >/dev/null && command -v mcs >/dev/null; then
    compiler=(mcs)
elif [[ -x /tmp/monom/usr/bin/mono && -O /tmp/monom ]]; then
    export PATH="/tmp/monom/usr/bin:$PATH"
    export MONO_CFG_DIR=/tmp/monom/etc
    export LD_LIBRARY_PATH=/tmp/monom/usr/lib:/tmp/monom/usr/lib/x86_64-linux-gnu
    export MONO_GAC_PREFIX=/tmp/monom/usr
    compiler=(mono /tmp/monom/usr/lib/mono/4.5/mcs.exe)
else
    echo 'W Ubuntu w WSL zainstaluj Mono poleceniem sudo apt install mono-devel'
    exit 1
fi
mkdir -p Miasta/bin
"${compiler[@]}" -r:System.Web -out:Miasta/bin/Serwer.exe Serwer.cs
exec mono Miasta/bin/Serwer.exe
