#!/bin/bash

gcc src/Train_EmergencyBrake_Program.c Unity/Build.O_Files/unity.o test/test_Train_EmergencyBrake.c -o RunMe.exe

./RunMe.exe