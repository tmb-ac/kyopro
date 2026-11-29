#!/usr/bin/bash

today=`date +%m_%d_%H:%M:%S`
cp main.cpp backup/$today.cpp
code backup/$today.cpp