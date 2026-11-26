#!/bin/sh
for file in $(ls 2*.sh); do
more $file
done
