#!/bin/bash
rm GraphBasedHammingSearch.cpp
rm GraphBasedHammingSearchMulti.cpp
rm GraphBasedHammingSearch.cpython-37m-x86_64-linux-gnu.so
rm GraphBasedHammingSearchMulti.cpython-37m-x86_64-linux-gnu.so
python setup.py clean --all
python setup.py build_ext --inplace
python test_build.py
