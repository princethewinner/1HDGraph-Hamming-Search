/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingTree.hpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 10:23 AM
 */

#ifndef HAMMINGTREE_HPP
#define HAMMINGTREE_HPP

#include "Node.hpp"
#include "declerations.hpp"

#include <vector>
#include <map>
#include <string>

class HammingTree{
    
    protected: Node* root;
    protected: vec_int_1d bitorder;
    protected: int n_bits;
    protected: int n_samples;
    protected: vec_str_1d codebook;
    protected: int n_nodes;
    protected: int n_partitions;
    protected: bool store_codebook;
    
    
    public: HammingTree(vec_int_1d bitorder, bool store_codebook);
    public: ~HammingTree();
    
    public: map_str_int insertMulti(const vec_str_1d& keylist, const vec_int_1d& vallist);
    public: map_str_vec_int_2d searchELEbyNN(const vec_str_1d& key, int min_nn, int start_dist);
    public: vec_str_1d keyInTree();
    public: std::string printTree();
    public: int getBitLength();
    
    private: void __insert(const std::string& key, int value);
    private: void __searchELEFull(const std::string& key, int min_dist, int max_dist, Node * curr_root, int curr_dist, list_int_1d& values);
    private: void __keyInTree(Node * curr_root, vec_str_1d& values, std::string st);
    private: void __printTree(Node * curr_root, std::string st, vec_str_1d& values);
    private: void __deleteTree(Node * curr_root);

};


#endif /* HAMMINGTREE_HPP */

