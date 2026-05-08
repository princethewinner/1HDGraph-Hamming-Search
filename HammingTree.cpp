/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingTree.cpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 10:31 AM
 */

#include "HammingTree.hpp"
#include "utils.hpp"
#include "declerations.hpp"
#include <chrono>
#include <iostream>
#include <sstream>

HammingTree::HammingTree(vec_int_1d bitorder, bool store_codebook){
    
    this->bitorder = bitorder;
    this->store_codebook = store_codebook;
    
    this->n_nodes = 0;
    this->n_bits = 0;
    this->n_samples = 0;
    this->n_partitions = 0;
    
    this->root = new Node();
    
}

void HammingTree::__deleteTree(Node* curr_root){
    
    if(curr_root->left != nullptr)  this->__deleteTree(curr_root->left);
    if(curr_root->right != nullptr) this->__deleteTree(curr_root->right);
    
    delete curr_root;
}

HammingTree::~HammingTree(){
    this->__deleteTree(this->root);
}

void HammingTree::__insert(const std::string& key, int value){
    
    Node * curr_root = this->root;
    int bit_length = key.size();
    
    if(this->n_bits < bit_length){
        this->n_bits = bit_length;
    }
    
    for(int i=0; i<bit_length; i++){
        
        if(key.at(this->bitorder.at(i)) == '0'){
            if(curr_root->left == nullptr){
                this->n_nodes++;
                curr_root->left = new Node(this->n_nodes, '0', i+1);
            }
            curr_root = curr_root->left;
        }
        else if(key.at(this->bitorder.at(i)) == '1'){
            if(curr_root->right == nullptr){
                this->n_nodes++;
                curr_root->right = new Node(this->n_nodes, '1', i+1);
            }
            curr_root = curr_root->right;
        }
    }
    
    curr_root->data.push_back(value);
    curr_root->is_leaf = true;
    curr_root->partition_id = this->n_partitions;
    this->n_partitions++;
    
    if(this->store_codebook){
        this->codebook.push_back(key);
    }
    
    return;
    
}

map_str_int HammingTree::insertMulti(const vec_str_1d& keylist, const vec_int_1d& vallist){
    
    map_str_int time_map;
    int key_list_size = keylist.size();
    int val_list_size = vallist.size();
    
    int prec_power = MY_MICROSEC; //Specifies returned time in micro second
    int time_consumed = 0;
    
    if(key_list_size != val_list_size){
        std::cout << "keylist and vallist size do not match. Returning without creating tree" << std::endl;
        return time_map;
    }
    
    this->n_samples += key_list_size;
    
    auto start = std::chrono::high_resolution_clock::now();
    for(int i=0; i<key_list_size; i++){
        this->__insert(keylist.at(i), vallist.at(i));
    }
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
    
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

void HammingTree::__searchELEFull(const std::string& key, int min_dist, int max_dist, Node* curr_root, int curr_dist, list_int_1d& values){
    
    int ham_dist = 0;
    
    if(curr_dist >= min_dist && curr_root->is_leaf){
        values.insert(values.end(), curr_root->data.begin(), curr_root->data.end());
        return;
    }
    
    if(curr_root->left != nullptr){
        if(curr_root->left->key != key.at(this->bitorder.at(curr_root->height))){ //current root height will always be one less to its child for full tree. 
                                                                                  //hence, curr_root->left->height - 1 is replaced with curr_root->height.
                                                                                  //This optimization is done to save extra subtraction operation during search.
            ham_dist = 1;
            
        }
        else{
            ham_dist = 0;
        }
        
        if(curr_dist + ham_dist <= max_dist){
            this->__searchELEFull(key, min_dist, max_dist, curr_root->left, curr_dist + ham_dist, values);
        }
        
    }
    
    if(curr_root->right != nullptr){
        if(curr_root->right->key != key.at(this->bitorder.at(curr_root->height))){
            ham_dist = 1;
        }
        else{
            ham_dist = 0;
        }
        
        if(curr_dist + ham_dist <= max_dist){
            this->__searchELEFull(key, min_dist, max_dist, curr_root->right, curr_dist + ham_dist, values);
        }
        
    }
    
}

map_str_vec_int_2d HammingTree::searchELEbyNN(const vec_str_1d& key, int min_nn, int start_dist){
    
    
    int n_keys = key.size();
    vec_int_2d nn_values(n_keys);
    
    int prec_power = MY_MICROSEC; //Specifies returned time in micro second
    int time_consumed = 0;
    
    map_str_vec_int_2d ret_val;
    vec_int_2d time;
    
    if(min_nn > this->n_samples){
        min_nn = this->n_samples;
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    for(int i=0; i<n_keys; i++){
        
        int min_dist = 0;
        int max_dist = start_dist;
        list_int_1d retrieved_values;
        while(retrieved_values.size() < min_nn){
            this->__searchELEFull(key.at(i), min_dist, max_dist, this->root, 0, retrieved_values);
            max_dist++;
            min_dist = max_dist;
        }
        
        vec_int_2d ham_dist(this->n_bits + 1); // Size of this container is equal to max possible hamming distance.       
        
        for(list_int_1d::iterator it = retrieved_values.begin(); it != retrieved_values.end(); ++it){
            int hd = getHamDist(this->codebook.at(*it), key.at(i));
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
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
    
    if(duration > MY_MICRO_SEC_PREC){
        duration = duration/MY_PREC;
        prec_power = MY_MILLISEC;
    }
    
    if(prec_power == MY_MILLISEC && duration > MY_MILLI_SEC_PREC){
        duration = duration/MY_PREC;
        prec_power = MY_SEC;
    }
    
    time_consumed = static_cast<int>(duration);
    
    time.resize(1);
    time.at(0).push_back(time_consumed);
    time.at(0).push_back(prec_power);
    
    ret_val["time_prec"] = time;
    ret_val["values"] = nn_values;
    
    return ret_val;
    
}

void HammingTree::__keyInTree(Node* curr_root, vec_str_1d& values, std::string st){
    
    vec_int_1d v;
    
    if(!curr_root->isDefaultKey()){
        st += curr_root->key;
    }
    
    if(curr_root->is_leaf){
        v = curr_root->data;
        values.push_back(st + "_" + join<int>(v, '|'));
        return;
    }
    
    if (curr_root->left != nullptr){
        this->__keyInTree(curr_root->left, values, st);
    }
    
    if (curr_root->right != nullptr){
        this->__keyInTree(curr_root->right, values, st);
    }
    
}

vec_str_1d HammingTree::keyInTree(){
    
    vec_str_1d values;
    this->__keyInTree(this->root, values, "");
    return values;
    
}

void HammingTree::__printTree(Node* curr_root, std::string st, vec_str_1d& values){
    
    std::stringstream ss;
        
    if (curr_root != nullptr){
        
        if (curr_root->left != nullptr){
            values.push_back(st + "->" + st + "l;");
        }
        if (curr_root->right != nullptr){
            values.push_back(st + "->" + st + "r;");
        }
        
        ss << st;
        ss << " [label=\"K";
        ss << curr_root->key;
        ss << "\nP-";
        ss << curr_root->identifier;
        ss << "\nH";
        ss << curr_root->height;
        if(curr_root->is_leaf){
            ss << "\nPID ";
            ss << curr_root->partition_id;
        }
        ss << "\"];";
        
        values.push_back(ss.str());
        this->__printTree(curr_root->left, st+"l", values);
        this->__printTree(curr_root->right, st+"r", values);
    }
    
}



std::string HammingTree::printTree(){
    vec_str_1d values;
    values.push_back("digraph G {");
    this->__printTree(this->root, "p", values);
    values.push_back("}");
    return join<std::string>(values, '\n');
}

int HammingTree::getBitLength(){
    return this->n_bits;
}