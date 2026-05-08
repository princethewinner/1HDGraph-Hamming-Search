/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   main.cpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 9:58 AM
 */


#include "declerations.hpp"
#include "HammingGraphSearch.hpp"
#include "HammingGraphSearchMulti.hpp"
#include "utils.hpp"

#include <cstdlib>
#include <vector>
#include <fstream>
#include <iostream>

int main(){
    
    vec_flt_2d weights({
                        {1, -1.5}, 
                        {1.9, 1},
                        {1, 10},
                        {1, 10},
                        {3, 1},
                        {10, 1},
                        {1, 15}

                        });
    
    vec_flt_2d norm_weights = normalize(weights);
    vec_flt_1d biases({0.1, 0, -0.5, 0.2, -0.5, 0.6, -0.35});
    
    vec_flt_2d points({
                        {-0.75, 0.75},
                        {-0.85, 0.5},
                        {-0.35, 0.45},
                        {-0.25, 0.1},
                        {-0.05, -0.1},
                        {0, -0.75},
                        {0.55, -0.5},
                        {0.9, -0.4},
                        {0.42, 0.1},
                        {0.02, 0.2},
                        {0.9, 0.35},
                        {0.35, 0.75},
                        {0.8, 0.1}

                    });
    
    vec_str_1d bitstring({
                            "0001101", 
                            "0011101", 
                            "0011111", 
                            "0011110", 
                            "1011110", 
                            "1010110", 
                            "1110110", 
                            "1110010", 
                            "1111110", 
                            "0111110", 
                            "1111011", 
                            "0101011", 
                            "1111010"

                        });

    vec_int_1d indexes({0,1,2,3,4,5,6,7,8,9,10,11,12});
    vec_int_1d bitorder({0,1,2,3,4,5,6});

    vec_str_1d teststring({
                            "0111111", 
                            "0101111", 
                            "0001111", 
                            "0011100", 
                            "0010100", 
                            "1010100"
                        });
    
    HammingGraphSearch hm(bitorder, true);
    hm.insertMulti(bitstring, indexes);
    
    auto tree = hm.printTree();
    std::cout << "Tree printed" << std::endl;
    std::ofstream myfile;
    myfile.open("test/tree_full.dot");
    myfile << tree;
    myfile.close();

    
    std::cout << "Full Tree" << std::endl;
    auto nearest_neighbor_full_tree = hm.searchELEbyNN(teststring, 6, 0);
    printVec(nearest_neighbor_full_tree["values"]);
    std::cout << std::endl;
                  
    //std::cout << "Compressing tree" << std::endl;
    hm.compress();
    
    
    auto compress_tree = hm.printTree();
    //std::cout << "Compressed tree printed" << std::endl;
    myfile.open("test/tree_compressed.dot");
    myfile << compress_tree;
    myfile.close();
    
    std::cout << "Compressed Tree" << std::endl;
    auto nearest_neighbor_compress_tree = hm.searchELECompressedMutatebyNN(teststring, 6, 0);
    printVec(nearest_neighbor_compress_tree["values"]);
    std::cout << std::endl;
    
    std::cout << "Optimizing tree" << std::endl;
    hm.optimize(weights, biases, points, false, 1);
    
    auto graph = hm.printGraph();
    std::cout << "Optimized graph printed" << std::endl;
    myfile.open("test/graph_radius1.dot");
    myfile << graph;
    myfile.close();
    
    std::cout << "Optimized Graph" << std::endl;
    auto nearest_neighbor_graph = hm.searchELECompressOptimizeMutatebyNN(teststring, 6);
    printVec(nearest_neighbor_graph["values"]);
    std::cout << std::endl;
    
    HammingGraphSearchMulti hgsm(2, 0);
    hgsm.insertMulti(bitstring, indexes);
    
    std::cout << "Shuffled bit order" << std::endl;
    printVec<int>(hgsm.bitorder);
    
    std::cout << "Compressing" << std::endl;
    hgsm.compress();
    
    std::cout << "Searching" << std::endl;
    auto nearest_neighbor_tree_multi = hgsm.search(teststring, 8, 0);
    
    std::cout << "Multi compress tree search result" << std::endl;
    printVec<int>(nearest_neighbor_tree_multi["values"]);
    
    hgsm.optimize(weights, biases, points, false, 1);
    
    auto nearest_neighbor_graph_multi = hgsm.search(teststring, 8, 0);
    
    std::cout << "Multi compress graph search result" << std::endl;
    printVec<int>(nearest_neighbor_graph_multi["values"]);

    return 0;
    
}