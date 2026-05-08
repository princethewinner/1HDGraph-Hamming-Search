# distutils: language = c++

cimport classes

cdef class pyHammingTree:

    cdef classes.HammingTree * ht

    def __cinit__(self, bitorder, store_codebook=True):
        self.ht = new classes.HammingTree(bitorder, store_codebook)

    def __dealloc__(self):
        del self.ht

cdef class pyHammingTreeCompress(pyHammingTree):

    cdef classes.HammingTreeCompress * htc

    def __cinit__(self, bitorder, store_codebook=True):
        self.htc = new classes.HammingTreeCompress(bitorder, store_codebook)

    def __dealloc__(self):
        del self.htc

cdef class pyHammingGraph(pyHammingTreeCompress):

    cdef classes.HammingGraph * hg

    def __cinit__(self, bitorder, store_codebook=True):
        self.hg = new classes.HammingGraph(bitorder, store_codebook)

    def __dealloc__(self):
        del self.hg

cdef class GraphBasedHammingSearch(pyHammingGraph):

    cdef classes.HammingGraphSearch * thisptr

    def __cinit__(self, bitorder, store_codebook=True):
        self.thisptr = new classes.HammingGraphSearch(bitorder, store_codebook)

    def insertMulti(self, keylist, vallist):
        return self.thisptr.insertMulti(keylist, vallist)

    def compress(self):
        return self.thisptr.compress()

    def optimize(self, weights=[[]], bias=[], data=[[]], select_plane=False, radius_fraction=1):
        return self.thisptr.optimize(weights, bias, data, select_plane, radius_fraction)

    def keyInTree(self):
        return self.thisptr.keyInTree()

    def printTree(self):
        return self.thisptr.printTree()

    def printGraph(self):
        return self.thisptr.printGraph()

    def searchELEbyNN(self, keys, min_nn=100, start_dist=0):
        return self.thisptr.searchELEbyNN(keys, min_nn, start_dist)

    def searchELECompressedMutatebyNN(self, keys, min_nn=100, start_mutate=0):
        return self.thisptr.searchELECompressedMutatebyNN(keys, min_nn, start_mutate)

    def searchELECompressedOptimizedMutatebyNN(self, keys, min_nn=100):
        return self.thisptr.searchELECompressOptimizeMutatebyNN(keys, min_nn)

    def __dealloc__(self):
        del self.thisptr

