/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingTreeCompress.hpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 2:59 PM
 */

#ifndef HAMMINGTREECOMPRESS_HPP
#define HAMMINGTREECOMPRESS_HPP

#include "declerations.hpp"
#include "HammingTree.hpp"

class HammingTreeCompress: public HammingTree{
    
    protected: bool is_compressed;
    
    public: HammingTreeCompress(vec_int_1d bitorder, bool store_codebook) : HammingTree(bitorder, store_codebook){
        this->is_compressed = false;
    }
    public: ~HammingTreeCompress(){}
    
    
    public: map_str_int compress();
    public: map_str_vec_int_2d searchELECompressedMutatebyNN(const vec_str_1d& key, int min_nn, int start_mutate);
    public: void searchELECompressedMutatebyNN(const vec_str_1d& key, int min_nn, int start_mutate, vec_uset_int_1d& values);
    
    private: bool __compress(Node * curr_node);
    private: void __searchELECompressedMutate(const std::string& key, int min_mutate, int max_mutate, Node * curr_root, int n_mutate, vec_int_1d& values, std::vector<Node *>& for_cleanup);
    private: void __searchELECompressedMutate(const std::string& key, int min_mutate, int max_mutate, Node * curr_root, int n_mutate, int& count, uset_int& values);
    
    
};


#endif /* HAMMINGTREECOMPRESS_HPP */

