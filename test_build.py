import numpy as np
from GraphBasedHammingSearch import GraphBasedHammingSearch
from GraphBasedHammingSearchMulti import GraphBasedHammingSearchMulti

weights = np.array([
                        [1,-1.5],
                        [1.9, 1],
                        [1, 10],
                        [1, 10],
                        [3, 1],
                        [10, 1],
                        [1, 15],
                    ])

norm_weights = weights / np.linalg.norm(weights, axis=1, keepdims=True)

biases = np.array([0.1, 0, -0.5, 0.2, -0.5, 0.6, -0.35])

points = np.array([
                    [-0.75, 0.75], #1
                    [-0.85, 0.5], #2
                    [-0.35, 0.45], #3
                    [-0.25, 0.1], #4
                    [-0.05, -0.1], #5
                    [0, -0.75], #6
                    [0.55, -0.5], #7
                    [0.9, -0.4], #8
                    [0.42, 0.1], #9
                    [0.02, 0.2], #10
                    [0.9, 0.35], #11
                    [0.35, 0.75], #12
                    [0.8, 0.1], #13
                ])


bitstring = [b'0001101', b'0011101', b'0011111', b'0011110', b'1011110', b'1010110', b'1110110', b'1110010', b'1111110', b'0111110', b'1111011', b'0101011', b'1111010']
indexes = np.array([0,1,2,3,4,5,6,7,8,9,10,11,12])
bitorder = [0, 1, 2, 3, 4, 5, 6]

testString = [b'0111111', b'0101111', b'0001111', b'0011100', b'0010100', b'1010100']

gbhs = GraphBasedHammingSearch(bitorder)
print('Inserting')
print(gbhs.insertMulti(bitstring, indexes))

print('Searching Full tree')
print(gbhs.searchELEbyNN(testString, min_nn=6))

print('Compressing')
print(gbhs.compress())

print('Searching compressed tree')
print(gbhs.searchELECompressedMutatebyNN(testString, min_nn=6))

print('Optimizing graph')
print(gbhs.optimize())

print('Searching optimized graph')
print(gbhs.searchELECompressedOptimizedMutatebyNN(testString, min_nn=6))

o_gbhs = GraphBasedHammingSearch(bitorder)
o_gbhs.insertMulti(bitstring, indexes)
o_gbhs.compress()

print('Plane selection optimization')
print(o_gbhs.optimize(weights, biases, points, True, 1))

print('Plane selection search')
print(o_gbhs.searchELECompressedOptimizedMutatebyNN(testString, min_nn=6))

print('Graph Search Multi')
hgsm = GraphBasedHammingSearchMulti(2, 0)

print('Inserting in multi graph')
print(hgsm.insertMulti(bitstring, indexes))

print('Shuffled bit order')
print(hgsm.bitorder)

print('Compressing multi')
print(hgsm.compress())

print('Tree search multi')
print(hgsm.search(testString, 6))

print('Optimizing multi')
print(hgsm.optimize())

print('Graph search multi')
print(hgsm.search(testString, 6))

#print('Keys in tree')
#print(hgsm.keyInTree())

#print('Graph')
#print(hgsm.printGraph())

#print('Tree')
#print(hgsm.printGraph())

o_hgsm = GraphBasedHammingSearchMulti(2, 0)
o_hgsm.insertMulti(bitstring, indexes)
o_hgsm.compress()

print('Plane selection Multi')
print(o_hgsm.optimize(weights, biases, points, True, 1))

print('Plane selection search')
print(o_hgsm.search(testString, min_nn=6))

