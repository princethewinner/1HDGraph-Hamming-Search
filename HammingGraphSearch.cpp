/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingGraphSearch.cpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 9:23 PM
 */

#include "HammingGraphSearch.hpp"
#include "utils.hpp"
#include <iostream>
#include <chrono>
#include <deque>

#define TOUCHED 3
#define VISITED 2
#define DATACOPIED 1
#define UNTOUCHED 0

void HammingGraphSearch::__oneShotSearch(const std::string& key, Node * curr_root, vec_int_1d& values, std::vector<Node *>& for_cleanup){

    //if(curr_root->search_status == 2){
    //    return;
    //}
    
    
    if(curr_root->is_leaf){
    
        //if(curr_root->search_status == UNTOUCHED){
            //auto start_insert = std::chrono::high_resolution_clock::now();
            values.insert(values.end(), curr_root->data.begin(), curr_root->data.end());
            //if(curr_root->search_status == 0){
                for_cleanup.push_back(curr_root);
            //}
            curr_root->search_status = DATACOPIED;
            //auto end_insert = std::chrono::high_resolution_clock::now();
            //insert_time += std::chrono::duration_cast<std::chrono::microseconds>(end_insert - start_insert).count();
        //}
        return;
    }
    
    int height = curr_root->left->height - 1;
    
    if(curr_root->left->search_status == UNTOUCHED){
        if(curr_root->left->key == key.at(this->bitorder.at(height)))
            this->__oneShotSearch(key, curr_root->left, values, for_cleanup);
    }

    if(curr_root->right->search_status == UNTOUCHED){
        if(curr_root->right->key == key.at(this->bitorder.at(height)))
            this->__oneShotSearch(key, curr_root->right, values, for_cleanup);
    }
    curr_root->search_status = TOUCHED;
    for_cleanup.push_back(curr_root);
    return;
    
    
}

void HammingGraphSearch::__oneShotSearchMutate(const std::string& key, Node * curr_root, int max_mutate, int n_mutate, vec_int_1d& values, std::vector<Node *>& for_cleanup){
          
    //if(n_mutate < curr_mutate){
    //    return;
    //}
    
    int inc_mutate = 0;
    
    if(curr_root->is_leaf){
        
        if(curr_root->search_status == UNTOUCHED){
            
            //auto start_insert = std::chrono::high_resolution_clock::now();
            values.insert(values.end(), curr_root->data.begin(), curr_root->data.end());
            //if(curr_root->search_status == UNTOUCHED){
                for_cleanup.push_back(curr_root);
            //}
            //curr_root->visited = true;
            //auto end_insert = std::chrono::high_resolution_clock::now();
            //insert_time += std::chrono::duration_cast<std::chrono::microseconds>(end_insert - start_insert).count();
        }
        
        curr_root->search_status = VISITED;
        
        Node * node;
        for(int i=0; i<curr_root->neighborhood_partitions.size(); i++){
            node = curr_root->neighborhood_partitions.at(i);
            if(node->search_status == UNTOUCHED){
                this->__oneShotSearch(key, node, values, for_cleanup);
            }
        }
        
        return;
    }
    
    //if(!curr_root->left->visited){
    if(curr_root->left->search_status != VISITED){
        inc_mutate = 0;
        if(curr_root->left->key != key.at(this->bitorder.at(curr_root->left->height - 1))){
            inc_mutate = 1;
        }

        if(n_mutate + inc_mutate <= max_mutate){
            this->__oneShotSearchMutate(key, curr_root->left, max_mutate, n_mutate + inc_mutate, values, for_cleanup);
        }
    }
    
    //if(!curr_root->right->visited){
    if(curr_root->right->search_status != VISITED){
        inc_mutate = 0;
        if(curr_root->right->key != key.at(this->bitorder.at(curr_root->right->height - 1))){
            inc_mutate = 1;
        }

        if(n_mutate + inc_mutate <= max_mutate){
            this->__oneShotSearchMutate(key, curr_root->right, max_mutate, n_mutate + inc_mutate, values, for_cleanup);
        }
    }
    
    //if(curr_root->left->visited && curr_root->right->visited){
    if(curr_root->left->search_status == VISITED && curr_root->right->search_status == VISITED){
        //curr_root->visited = true;
        //if(curr_root->search_status == 0){
        if(curr_root->search_status == UNTOUCHED){
            for_cleanup.push_back(curr_root);
        }
        curr_root->search_status = VISITED;
        
        //}
    }
    
    return;
}

/*void HammingGraphSearch::__searchELECompressOptimizedMutate(const std::string& key, int min_nn, vec_int_1d& values, std::vector<Node *>& for_cleanup){
           
    int max_mutate = 0;
    while(values.size() < min_nn){
        this->__oneShotSearchMutate(key, this->root, max_mutate, 0, values, for_cleanup);
        max_mutate += 1;
    }
    for(int i=0; i<for_cleanup.size(); i++){
        for_cleanup.at(i)->search_status = 0;
        for_cleanup.at(i)->visited = false;
    }    
}*/


map_str_vec_int_2d HammingGraphSearch::searchELECompressOptimizeMutatebyNN(const vec_str_1d& key, int min_nn){
    
    map_str_vec_int_2d ret_val;
    vec_int_2d time;
    
    if(!this->is_optimized){
        std::cout << "Tree not optimized, optimize tree first" << std::endl;
        return ret_val;
    }
    
    if(min_nn > this->n_samples){
        min_nn = this->n_samples;
    }
    
    int n_keys = key.size();
    vec_int_2d nn_values(n_keys);
    for(int i=0; i<n_keys; i++){
        nn_values.at(i).resize(min_nn);
    }
    
    int prec_power = MY_MICROSEC; //Specifies returned time in micro second
    int time_consumed = 0;
    
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<Node *> for_cleanup;    
    for_cleanup.reserve(this->n_nodes);
    
    //float cleanup_size = 0;
    //float retrived_count_size = 0;
    
    for(int i=0; i<n_keys; i++){
        
        vec_int_1d retrieved_values;
        retrieved_values.reserve(5*min_nn);
        //this->__searchELECompressOptimizedMutate(key.at(i), min_nn, retrieved_values, for_cleanup);

        int max_mutate = 0;
        while(retrieved_values.size() < min_nn){
            this->__oneShotSearchMutate(key.at(i), this->root, max_mutate, 0, retrieved_values, for_cleanup);
            max_mutate += 1;
        }

        for(int i=0; i<for_cleanup.size(); i++){
            for_cleanup.at(i)->search_status = UNTOUCHED;
            //for_cleanup.at(i)->visited = false;
        }    
        
        //cleanup_size += for_cleanup.size();
        //retrived_count_size += retrieved_values.size();
        
        selectTop(key.at(i), this->n_bits, min_nn, retrieved_values, this->codebook, nn_values.at(i));
        for_cleanup.clear();    
    }
    auto stop = std::chrono::high_resolution_clock::now();
    long long duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
    
    //std::cout << "Total cleanup size " << cleanup_size << std::endl;
    //std::cout << "Retrieved counts " << retrived_count_size/n_keys << std::endl;
    
    scaleTime(duration, prec_power);
    time_consumed = static_cast<int>(duration);
    
    time.resize(1);
    time.at(0).push_back(time_consumed);
    time.at(0).push_back(prec_power);
    
    
    ret_val["time_prec"] = time;
    ret_val["values"] = nn_values;
    
    return ret_val;    
    
}

void HammingGraphSearch::__oneShotSearch(const std::string& key, Node* curr_root, std::list<Node*>& next_turn, vec_int_1d& node_track, int& count, uset_int& values){

    if(curr_root->is_leaf){
    
        values.insert(curr_root->data.begin(), curr_root->data.end());
        next_turn.insert(next_turn.end(), curr_root->neighborhood_partitions.begin(), curr_root->neighborhood_partitions.end());
        node_track.at(curr_root->identifier) = 1;
        count += curr_root->data.size();
        
        return;
    }
    
    int height = curr_root->left->height - 1;
    
    if(curr_root->left->key == key.at(this->bitorder.at(height)))
        this->__oneShotSearch(key, curr_root->left, next_turn, node_track, count, values);
   
    if(curr_root->right->key == key.at(this->bitorder.at(height)))
        this->__oneShotSearch(key, curr_root->right, next_turn, node_track, count, values);
    
    node_track.at(curr_root->identifier) = 1;
    return;

    
}

void HammingGraphSearch::__searchELECompressOptimizedMutate(const std::string& key, int min_nn, uset_int& values){

    vec_int_1d node_track(this->n_nodes, 0);
    std::list<Node *> next_turn;
    
    Node * element;
    
    next_turn.push_back(this->root);
    int element_to_remove = 1;
    
    int retrieved_count = 0;
    
    while(retrieved_count < min_nn && element_to_remove > 0){
        while(element_to_remove > 0){
            element = next_turn.front();
            if(node_track.at(element->identifier) != 1){
                this->__oneShotSearch(key, element, next_turn, node_track, retrieved_count, values);
            }
            next_turn.pop_front();
            element_to_remove--;
        }   
        element_to_remove += next_turn.size();
    }
    
}

void HammingGraphSearch::searchELECompressOptimizeMutatebyNN(const vec_str_1d& key, int min_nn, vec_uset_int_1d& values){

    if(!this->is_optimized){
        std::cout << "Tree not optimized, optimize tree first" << std::endl;
        return;
    }

    int n_keys = key.size();
    
    if(values.size() != n_keys){
        values.resize(n_keys);
    }

    for(int i=0; i<key.size(); i++){
        this->__searchELECompressOptimizedMutate(key.at(i), min_nn, values.at(i));
    }
    
}