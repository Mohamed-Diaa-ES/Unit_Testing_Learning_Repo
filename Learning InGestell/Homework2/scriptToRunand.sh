#!/bin/bash

gcc src/Train_EmergencyBrake_Program.c Unity/Build.O_Files/unity.o \
     test/test_Train_EmergencyBrake.c test/FakeTractionHardware/FakeTractionHardware.c\
     test/FakeHardwareBrake/FakeBrakeHardware.c  test/FakeEmergencySensors/FakeEmergecnySensors.c -o ./RunTest/RunMe.exe

./RunTest/RunMe.exe