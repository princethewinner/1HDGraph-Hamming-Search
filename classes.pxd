from libcpp.vector cimport vector
from libcpp.string cimport string
from libcpp.map cimport map
from libcpp cimport bool

cdef extern from "HammingTree.hpp":
    cdef cppclass HammingTree:
        HammingTree(vector[int], bool) except+

cdef extern from "HammingTreeCompress.hpp":
    cdef cppclass HammingTreeCompress(HammingTree):
        HammingTreeCompress(vector[int], bool) except+

cdef extern from "HammingGraph.hpp":
    cdef cppclass HammingGraph(HammingTreeCompress):
        HammingGraph(vector[int], bool) except+

cdef extern from "HammingGraphSearch.hpp":
    cdef cppclass HammingGraphSearch(HammingGraph):
        HammingGraphSearch(vector[int], bool) except+

        map[string, int] insertMulti(const vector[string]&, const vector[int]&)
        map[string, int] compress()
        map[string, int] optimize(const vector[vector[float]]&, const vector[float]&, const vector[vector[float]]&, bool, float)

        vector[string] keyInTree()
        string printTree()
        string printGraph()

        map[string, vector[vector[int]]] searchELEbyNN(const vector[string]&, int, int)
        map[string, vector[vector[int]]] searchELECompressedMutatebyNN(const vector[string]&, int, int)
        map[string, vector[vector[int]]] searchELECompressOptimizeMutatebyNN(const vector[string]&, int)

cdef extern from "HammingGraphSearchMulti.hpp":
    cdef cppclass HammingGraphSearchMulti:

        vector[vector[int]] bitorder

        HammingGraphSearchMulti(int, int) except+

        map[string, vector[int]] insertMulti(const vector[string]&, const vector[int]&)
        map[string, vector[int]] compress()
        map[string, vector[int]] optimize(const vector[vector[float]]&, const vector[float]&, const vector[vector[float]]&, bool, float)
        map[string, vector[vector[int]]] search(const vector[string]&, int, int)

        vector[string] printTree()
        vector[string] printGraph()
        vector[vector[string]] keyInTree()
