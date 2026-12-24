# lapack_test

LAPACK Numerical Routines & C++ Integration

A C++ testbed for exploring, benchmarking, and verifying dense linear algebra routines using LAPACK.

Overview

This repository contains C++ implementations and test drivers built with CMake to evaluate numerical linear algebra operations (such as linear system solvers, matrix factorizations, and eigenvalue routines) via standard LAPACK interfaces.

Project Structure

• src/ — Core C++ wrappers and numerical routines interfacing with LAPACK.
• app/ — Executable test drivers for validating accuracy and performance.
• CMakeLists.txt — Cross-platform build configuration linking against system BLAS/LAPACK libraries.

Build Instructions

bash
mkdir build && cd build
cmake ..
cmake --build .
Use code with caution.

Dependencies

• C++ compiler with C++17 support (GCC / Clang)
• CMake >= 3.16
• BLAS & LAPACK development libraries
