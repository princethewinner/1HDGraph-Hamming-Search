/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingTreeCompress.cpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 2:59 PM
 */

#include "declerations.hpp"
#include "HammingTreeCompress.hpp"
#include "utils.hpp"
#include <chrono>
#include <iostream>

#define VISITED 2
#define DATACOPIED 1
#define UNTOUCHED 0


bool HammingTreeCompress::__compress(Node* curr_node){
    
    bool l_none, r_none;
    bool left_prune, right_prune;
    vec_int_1d val;
    Node * temp_ptr;
    
    l_none = true;
    r_none = true;
    left_prune = false;
    right_prune = false;
    
    if (curr_node->left != nullptr){
        l_none = false;
        
        if(!curr_node->left->is_leaf){
            left_prune = this->__compress(curr_node->left);
        }
        else{
            left_prune = true;
        }
        
        val.insert(val.end(), curr_node->left->data.begin(), curr_node->left->data.end());
        
    }
    
    if (curr_node->right != nullptr){
        r_none = false;
        
        if(!curr_node->right->is_leaf){
            right_prune = this->__compress(curr_node->right);
        }
        else{
            right_prune = true;
        }
        
        val.insert(val.end(), curr_node->right->data.begin(), curr_node->right->data.end());
        
    }

    if (l_none && r_none) return false; //Can return anything does not matter.
    
    if(left_prune && right_prune) {
        return false;
    }
    else if (r_none){
                
        temp_ptr = curr_node->left;
               
        curr_node->is_leaf = temp_ptr->is_leaf;
        curr_node->left = temp_ptr->left;
        curr_node->right = temp_ptr->right;
        curr_node->partition_id = temp_ptr->partition_id;
        curr_node->data.insert(curr_node->data.end(), temp_ptr->data.begin(), temp_ptr->data.end());
        
        delete temp_ptr;
        return true;
    }
    else if (l_none){
        
        temp_ptr = curr_node->right;
                
        curr_node->is_leaf = temp_ptr->is_leaf;
        curr_node->left = temp_ptr->left;
        curr_node->right = temp_ptr->right;
        curr_node->partition_id = temp_ptr->partition_id;
        curr_node->data.insert(curr_node->data.end(), temp_ptr->data.begin(), temp_ptr->data.end());

        delete temp_ptr;
        return true;
    }
    else return false;
}

map_str_int HammingTreeCompress::compress(){
    
    map_str_int time_map;
    int time_consumed = 0;
    int prec_power = MY_MICROSEC;
    
    auto start = std::chrono::high_resolution_clock::now();
    this->__compress(this->root);
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
    
    this->is_compressed = true;

    if(duration > MY_MICRO_SEC_PREC){
        duration = duration/MY_PREC;
        prec_power = MY_MILLISEC;
    }
    
    if(prec_power == MY_MILLISEC && duration > MY_MILLI_SEC_PREC){
        duration = duration/MY_PREC;
        prec_power = MY_SEC;
    }
    
    time_consumed = static_cast<int>(duration);

    time_map["time"] = time_consumed;
    time_map["prec"] = prec_power;
    
    return time_map;
    
}

void HammingTreeCompress::__searchELECompressedMutate(const std::string& key, int min_mutate, int max_mutate, Node* curr_root, int n_mutate, vec_int_1d& values, std::vector<Node *>& for_cleanup){
    
    int inc_mutate = 0;
    
    if(curr_root->is_leaf){
        if(n_mutate >= min_mutate){
            values.insert(values.end(), curr_root->data.begin(), curr_root->data.end());
            //curr_root->visited = true;
            curr_root->search_status = VISITED;
            for_cleanup.push_back(curr_root);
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
            this->__searchELECompressedMutate(key, min_mutate, max_mutate, curr_root->left, n_mutate + inc_mutate, values, for_cleanup);
        }
    }

    //if(!curr_root->right->visited){
    if(!curr_root->right->search_status != VISITED){
        inc_mutate = 0;
        if(curr_root->right->key != key.at(this->bitorder.at(curr_root->right->height - 1))){
            inc_mutate = 1;
        }

        if(n_mutate + inc_mutate <= max_mutate){
            this->__searchELECompressedMutate(key, min_mutate, max_mutate, curr_root->right, n_mutate + inc_mutate, values, for_cleanup);
        }
    }
    
    //if(curr_root->left->visited && curr_root->right->visited){
    if(curr_root->left->search_status == VISITED && curr_root->right->search_status == VISITED){
        //curr_root->visited = true;
        curr_root->search_status = VISITED;
        for_cleanup.push_back(curr_root);
    }
}


map_str_vec_int_2d HammingTreeCompress::searchELECompressedMutatebyNN(const vec_str_1d& key, int min_nn, int start_mutate){
    
    map_str_vec_int_2d ret_val;
    vec_int_2d time;
    
    if(!this->is_compressed){
        std::cout << "Tree not compressed yet, returning without result" << std::endl;
        return ret_val;
    }
    
    int n_keys = key.size();
    vec_int_2d nn_values(n_keys);
    for(int i=0; i<n_keys; i++){
        nn_values.at(i).resize(min_nn);
    }
    
    int prec_power = MY_MICROSEC; //Specifies returned time in micro second
    int time_consumed = 0;
        
    if(min_nn > this->n_samples){
        min_nn = this->n_samples;
    }

    
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<Node *> for_cleanup;
    for_cleanup.reserve(this->n_nodes);
    
    //float cleanup_size = 0;
    //float retrived_count_size = 0;
    
    for(int i=0; i<n_keys; i++){
        
        int min_mutate = 0;
        int max_mutate = start_mutate;

        vec_int_1d retrieved_values;
        retrieved_values.reserve(5*min_nn);
        while(retrieved_values.size() < min_nn){
            this->__searchELECompressedMutate(key.at(i), min_mutate, max_mutate, this->root, 0, retrieved_values, for_cleanup);
            max_mutate++;
            min_mutate = max_mutate;
        }
        for(int i=0; i<for_cleanup.size(); i++){
            //for_cleanup.at(i)->visited = false;
            for_cleanup.at(i)->search_status = UNTOUCHED;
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

void HammingTreeCompress::__searchELECompressedMutate(const std::string& key, int min_mutate, int max_mutate, Node* curr_root, int n_mutate, int& count, uset_int& values){
    
    int inc_mutate = 0;
    
    if(curr_root->is_leaf){
        if(n_mutate >= min_mutate){
            values.insert(curr_root->data.begin(), curr_root->data.end());
            count += curr_root->data.size();
        }
        return;
    }
    
    int height = curr_root->left->height - 1;
    
    inc_mutate = 0;
    if(curr_root->left->key != key.at(this->bitorder.at(height))){
        inc_mutate = 1;
    }
    if(n_mutate + inc_mutate <= max_mutate){
        this->__searchELECompressedMutate(key, min_mutate, max_mutate, curr_root->left, n_mutate + inc_mutate, count, values);
    }
    
    inc_mutate = 0;
    if(curr_root->right->key != key.at(this->bitorder.at(height))){
        inc_mutate = 1;
    }
    if(n_mutate + inc_mutate <= max_mutate){
        this->__searchELECompressedMutate(key, min_mutate, max_mutate, curr_root->right, n_mutate + inc_mutate, count, values);
    }
    return;
}

void HammingTreeCompress::searchELECompressedMutatebyNN(const vec_str_1d& key, int min_nn, int start_mutate, vec_uset_int_1d& values){

    if(!this->is_compressed){
        std::cout << "Tree not compressed yet, returning without result" << std::endl;
        return;
    }
    
    int n_keys = key.size();
    
    if(values.size() != n_keys){
        values.resize(n_keys);
    }
    
    for(int i=0; i<n_keys; i++){
        int min_mutate = 0;
        int max_mutate = start_mutate;
        int retrieved_samples = 0;
        while(retrieved_samples < min_nn){
            this->__searchELECompressedMutate(key.at(i), min_mutate, max_mutate, this->root, 0, retrieved_samples, values.at(i));
            max_mutate++;
            min_mutate = max_mutate;
        }
    }
    return;
}