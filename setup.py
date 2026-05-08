#!/usr/bin/env python3
#encoding: UTF-8

from distutils.core import setup, Extension
from Cython.Build import cythonize

import os

os.environ['CFLAGS'] = ' -g -std=c++11 -lm'

setup(ext_modules = cythonize(Extension('GraphBasedHammingSearch',
                                        sources=['HammingTree.cpp', 'HammingTreeCompress.cpp', 'HammingGraph.cpp', 'HammingGraphSearch.cpp', 'utils.cpp', 'Node.cpp', 'GraphBasedHammingSearch.pyx'],
                                        language='c++')),
        version=1, author='Aashi Jindal & Prashant Gupta', name='GraphBasedHammingSearch',  language_level='3')

setup(ext_modules = cythonize(Extension('GraphBasedHammingSearchMulti',
                                        sources=['HammingTree.cpp', 'HammingTreeCompress.cpp', 'HammingGraph.cpp', 'HammingGraphSearch.cpp', 'HammingGraphSearchMulti.cpp', 'utils.cpp', 'Node.cpp', 'GraphBasedHammingSearchMulti.pyx'],
                                        language='c++')),
        version=1, author='Aashi Jindal & Prashant Gupta', name='GraphBasedHammingSearchMulti', language_level='3')

