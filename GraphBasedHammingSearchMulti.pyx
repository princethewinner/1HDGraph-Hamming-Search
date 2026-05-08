# distutils: language = c++

cimport classes

cdef class GraphBasedHammingSearchMulti:

    cdef classes.HammingGraphSearchMulti * thisptr

    def __cinit__(self, int n_trials, int seed):
        self.thisptr = new classes.HammingGraphSearchMulti(n_trials, seed)

    def insertMulti(self, keylist, vallist):
        return self.thisptr.insertMulti(keylist, vallist)

    def compress(self):
        return self.thisptr.compress()

    def optimize(self, weights=[[]], bias=[], data=[[]], select_plane=False, radius_fraction=1):
        return self.thisptr.optimize(weights, bias, data, select_plane, radius_fraction)

    def search(self, keys, min_nn, start_mutate=0):
        return self.thisptr.search(keys, min_nn, start_mutate)

    def printTree(self):
        return self.thisptr.printTree()

    def printGraph(self):
        return self.thisptr.printGraph()

    def keyInTree(self):
        return self.thisptr.keyInTree()

    @property
    def bitorder(self):
        return self.thisptr.bitorder

