/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingGraphSearchMulti.cpp
 * Author: aashi & prashant
 *
 * Created on 10 August, 2019, 12:40 AM
 */

#include "declerations.hpp"
#include "HammingGraphSearchMulti.hpp"
#include "utils.hpp"
#include <chrono>

HammingGraphSearchMulti::HammingGraphSearchMulti(int n_trials, int seed){
    this->n_trials = n_trials;
    this->seed = seed;
    this->n_bits = 0;
    this->is_optimized = false;
    this->is_compressed = false;
}

HammingGraphSearchMulti::~HammingGraphSearchMulti(){
    for(int i=0; i<this->n_trials; i++){
        delete this->graph.at(i);
    }
}

map_str_vec_int_1d HammingGraphSearchMulti::insertMulti(const vec_str_1d& keylist, const vec_int_1d& vallist){

    map_str_vec_int_1d time_map;
    vec_int_1d time_spent;
    
    int n_bits = keylist.at(0).size();
    vec_int_1d orig_bitorder;
       
    orig_bitorder.resize(n_bits);
    for(int i=0; i<n_bits; i++)
        orig_bitorder.at(i) = i;
    
    
    auto start_permut = std::chrono::high_resolution_clock::now();
    this->bitorder = shuffle<int>(orig_bitorder, this->seed, this->n_trials);
    auto stop_permut = std::chrono::high_resolution_clock::now();
    auto permut_duration = std::chrono::duration_cast<std::chrono::microseconds>(stop_permut - start_permut).count();
    
    this->codebook.insert(this->codebook.end(), keylist.begin(), keylist.end());
    
    int prec_power = MY_MICROSEC;
    
    if(permut_duration > MY_MICRO_SEC_PREC){
        permut_duration = permut_duration/MY_PREC;
        prec_power = MY_MILLISEC; //Specifies returned time is in milliseconds.
    }
    
    if(prec_power == MY_MILLISEC && permut_duration > MY_MILLI_SEC_PREC){
        permut_duration = permut_duration/MY_PREC;
        prec_power = MY_SEC; //Specifies returned time is in seconds.
    }
    
    int permut_time = static_cast<int>(permut_duration);
    time_spent.push_back(permut_time);
    time_spent.push_back(prec_power);
          
    time_map["permutation_time"] = time_spent;
    
    
    for(int i=0; i<this->n_trials; i++){
        HammingGraphSearch * gph = new HammingGraphSearch(this->bitorder.at(i), false);
        auto start_insert = std::chrono::high_resolution_clock::now();
        gph->insertMulti(keylist, vallist);
        auto stop_insert = std::chrono::high_resolution_clock::now();
        auto insert_duration = std::chrono::duration_cast<std::chrono::microseconds>(stop_insert - start_insert).count();
        
        int insert_prec_power = MY_MICROSEC;
        if(insert_duration > MY_MICRO_SEC_PREC){
            insert_duration = insert_duration/MY_PREC;
            insert_prec_power = MY_MILLISEC; //Specifies returned time is in milliseconds.
        }

        if(insert_prec_power == MY_MILLISEC && insert_duration > MY_MILLI_SEC_PREC){
            insert_duration = insert_duration/MY_PREC;
            insert_prec_power = MY_SEC; //Specifies returned time is in seconds.
        }
        
        int insert_time = static_cast<int>(insert_duration);
        
        time_spent.clear();
        time_spent.push_back(insert_time);
        time_spent.push_back(insert_prec_power);
        
        time_map["construction_tree_" + std::to_string(i + 1)] = time_spent;
        
        this->graph.push_back(gph);
    }
    
    this->n_bits = this->graph.at(0)->getBitLength();
    
    return time_map;
}

map_str_vec_int_1d HammingGraphSearchMulti::compress(){
    
    map_str_vec_int_1d time_map;
    vec_int_1d time_spent;
    
    for(int i=0; i<this->n_trials; i++){
        auto start = std::chrono::high_resolution_clock::now();
        this->graph.at(i)->compress();
        auto stop = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
        
        int prec_power = MY_MICROSEC;

        if(duration > MY_MICRO_SEC_PREC){
            duration = duration/MY_PREC;
            prec_power = MY_MILLISEC; //Specifies returned time is in milliseconds.
        }

        if(prec_power == MY_MILLISEC && duration > MY_MILLI_SEC_PREC){
            duration = duration/MY_PREC;
            prec_power = MY_SEC; //Specifies returned time is in seconds.
        }

        int time_elapsed = static_cast<int>(duration);
        
        time_spent.clear();
        time_spent.push_back(time_elapsed);
        time_spent.push_back(prec_power);
        
        time_map["compression_" + std::to_string(i+1)] = time_spent;
        
    }
    this->is_compressed = true;
    return time_map;
    
}

map_str_vec_int_1d HammingGraphSearchMulti::optimize(const vec_flt_2d& weights, const vec_flt_1d& bias, const vec_flt_2d& data, bool select_plane, float radius_fraction){

    map_str_vec_int_1d time_map;
    vec_int_1d time_spent;
    
    for(int i=0; i<this->n_trials; i++){
        
        auto start = std::chrono::high_resolution_clock::now();
        this->graph.at(i)->optimize(weights, bias, data, select_plane, radius_fraction);
        auto stop = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
        
        int prec_power = MY_MICROSEC;

        if(duration > MY_MICRO_SEC_PREC){
            duration = duration/MY_PREC;
            prec_power = MY_MILLISEC; //Specifies returned time is in milliseconds.
        }

        if(prec_power == MY_MILLISEC && duration > MY_MILLI_SEC_PREC){
            duration = duration/MY_PREC;
            prec_power = MY_SEC; //Specifies returned time is in seconds.
        }

        int time_elapsed = static_cast<int>(duration);
        
        time_spent.clear();
        time_spent.push_back(time_elapsed);
        time_spent.push_back(prec_power);
        
        time_map["optimization_" + std::to_string(i+1)] = time_spent;
        
    }
    
    this->is_optimized = true;
    return time_map;
}

map_str_vec_int_2d HammingGraphSearchMulti::search(const vec_str_1d& keys, int min_nn, int start_mutate){
    
    map_str_vec_int_2d result;
    vec_int_2d time;
    int rehash_factor = 5;
    
    long long search_time = 0;
    long long total_time = 0;
    
    if(!this->is_compressed){
        std::cout << "Tree not compressed yet. Compress it before searching." << std::endl;
        return result;
    }
    
    int n_keys = keys.size();
    vec_int_2d nn_values(n_keys);
    
    vec_uset_int_1d retrieved_samples(n_keys);
    for(int i=0; i<n_keys; i++){
        retrieved_samples.at(i).rehash(rehash_factor * min_nn);
    }
    
    for(int i=0; i<this->n_trials; i++){
        HammingGraphSearch * g = this->graph.at(i);
        
        auto start = std::chrono::high_resolution_clock::now();
        if(this->is_optimized){
            g->searchELECompressOptimizeMutatebyNN(keys, min_nn, retrieved_samples);
        }
        else{
            g->searchELECompressedMutatebyNN(keys, min_nn, start_mutate, retrieved_samples);
        }
        auto stop = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
        search_time += duration;

    }
    
    
    auto start_compute = std::chrono::high_resolution_clock::now();
    for(int i=0; i<n_keys; i++){
    
        vec_int_2d ham_dist(this->n_bits + 1);
        
        for(uset_int::iterator it = retrieved_samples.at(i).begin(); it != retrieved_samples.at(i).end(); ++it){
            int hd = getHamDist(this->codebook.at(*it), keys.at(i));
            ham_dist.at(hd).push_back(*it);
        }
   
        int tc = 0;
        nn_values.at(i).resize(min_nn);
        for(int j=0; j<this->n_bits + 1; j++){
            
            int cont_size = ham_dist.at(j).size();
            if(cont_size > 0){
                if(tc + cont_size <= min_nn){                    
                    for(int k=0; k<cont_size; k++){
                        nn_values.at(i).at(tc) = ham_dist.at(j).at(k);
                        tc++;
                    }  
                }
                else{
                    int diff = min_nn - tc;
                    for(int k=0; k<diff; k++){
                        nn_values.at(i).at(tc) = ham_dist.at(j).at(k);
                        tc++;
                    }
                    break;
                }
            }
        }
    }
    auto stop_compute = std::chrono::high_resolution_clock::now();
    auto duration_compute = std::chrono::duration_cast<std::chrono::microseconds>(stop_compute - start_compute).count();

    total_time = search_time + duration_compute;

    int prec_power = MY_MICROSEC;
    
    if(total_time > MY_MICRO_SEC_PREC){
        total_time = total_time/MY_PREC;
        prec_power = MY_MILLISEC;
    }
    
    if(prec_power == MY_MILLISEC && total_time > MY_MILLI_SEC_PREC){
        total_time = total_time/MY_PREC;
        prec_power = MY_SEC;
    }
    
    int time_consumed = static_cast<int>(total_time);
    
    time.resize(1);
    time.at(0).push_back(time_consumed);
    time.at(0).push_back(prec_power);
    
    result["time_prec"] = time;
    result["values"] = nn_values;

   
    return result;
}

vec_str_1d HammingGraphSearchMulti::printTree(){
    vec_str_1d trees;
    trees.resize(this->n_trials);
    
    for(int i=0; i<this->n_trials; i++){
        HammingGraphSearch * g = this->graph.at(i);
        trees.at(i) = g->printTree();
    }
    return trees;
}

vec_str_1d HammingGraphSearchMulti::printGraph(){
    vec_str_1d graphs;
    graphs.resize(this->n_trials);
    
    for(int i=0; i<this->n_trials; i++){
        HammingGraphSearch * g = this->graph.at(i);
        graphs.at(i) = g->printGraph();
    }
    
    return graphs;
}

vec_str_2d HammingGraphSearchMulti::keyInTree(){
    vec_str_2d key;
    key.resize(this->n_trials);
    for(int i=0; i<this->n_trials; i++){
        HammingGraphSearch * g = this->graph.at(i);
        key.at(i) = g->keyInTree();
    }
    return key;
}