#!/bin/sh

export PATH="$PREFIX/bin:$PATH"
export PREFIX="$HOME/opt/cross"
export TARGET="i686-elf"

set -e
. ./headers.sh

for PROJECT in $PROJECTS; do
  (cd $PROJECT && DESTDIR="$SYSROOT" $MAKE install)
done
