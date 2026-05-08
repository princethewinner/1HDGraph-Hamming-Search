/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingGraphSearch.hpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 9:23 PM
 */

#ifndef HAMMINGGRAPHSEARCH_HPP
#define HAMMINGGRAPHSEARCH_HPP

#include "declerations.hpp"
#include "HammingGraph.hpp"

#include <vector>
#include <map>
#include <unordered_set>
#include <list>

class HammingGraphSearch : public HammingGraph{
    
    public: HammingGraphSearch(vec_int_1d bitorder, bool store_codebook) : HammingGraph(bitorder, store_codebook){}
    public: ~HammingGraphSearch(){}

    public: map_str_vec_int_2d searchELECompressOptimizeMutatebyNN(const vec_str_1d& key, int min_nn);
    public: void searchELECompressOptimizeMutatebyNN(const vec_str_1d& key, int min_nn, vec_uset_int_1d& values);
    
    //private: void __searchELECompressOptimizedMutate(const std::string& key, int min_nn, vec_int_1d& values, std::vector<Node *>& for_cleanup);
    private: void __searchELECompressOptimizedMutate(const std::string& key, int min_nn, uset_int& values);
    
    private: void __oneShotSearch(const std::string& key, Node * curr_root, std::list<Node *>& next_turn, vec_int_1d& node_track, int& count, uset_int& values);
    private: void __oneShotSearchMutate(const std::string& key, Node * curr_root, int n_mutate, int curr_mutate, vec_int_1d& values, std::vector<Node *>& for_cleanup);
    private: void __oneShotSearch(const std::string& key, Node * curr_root, vec_int_1d& values, std::vector<Node *>& for_cleanup);
    
};

#endif /* HAMMINGGRAPHSEARCH_HPP */

