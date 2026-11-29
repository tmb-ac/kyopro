#!/usr/bin/bash

if [ -e a.out ]; then
    rm a.out
fi

g++ -O2 main.cpp

if [ -e a.out ]; then
    echo "compiled"
    ./a.out < tools/in/0000.txt > out.txt
	code out.txt
fi