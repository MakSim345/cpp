@echo off

REM Run from a "Developer Command Prompt for VS" (cl.exe must be on PATH).
REM Linux: g++ -std=c++17 -O2 -o tdiff main.cpp
REM Or with CMake on either OS: cmake -B build && cmake --build build

cl /nologo /EHsc /std:c++17 /O2 /W4 main.cpp /Fe:tdiff.exe

REM For ninja:
REM rm build -rf
REM mkdir build
REM cd build
REM cmake -G "Ninja" -DCMAKE_BUILD_TYPE=Release -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded ..
REM ninja
REM cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded
