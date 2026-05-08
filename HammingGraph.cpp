/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingGraph.cpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 7:40 PM
 */

#include "declerations.hpp"
#include "HammingGraph.hpp"
#include "utils.hpp"
#include <string>
#include <iostream>
#include <chrono>
#include <algorithm>
#include <sstream>

void HammingGraph::__selectPlane(const vec_flt_2d& planes, const vec_flt_1d& bias, const vec_flt_2d& data, float radius_fraction, Node* curr_root, vec_int_1d key_planes){
    
    vec_flt_1d mean_sample;
    vec_flt_1d distances;
    float mean;
    float stdev;
    int ind;
    float d;
    float th;
    
    if(curr_root->is_leaf){
   
        mean_sample = mean_array_axis0<float>(data, curr_root->data);
        
        distances.resize(key_planes.size());
        for(int i=0; i<key_planes.size(); i++){
            ind = this->bitorder.at(key_planes.at(i));
            d = std::fabs((dot<float>(planes.at(ind), mean_sample) + bias.at(ind)) / norm<float>(planes.at(ind)));
            distances.at(i) = d;
        }
        
        mean_std<float>(distances, mean, stdev);
        th = mean + radius_fraction * stdev;
        
        for(int i=0; i<key_planes.size(); i++){
            if(distances.at(i) <= th){
                curr_root->important_planes.push_back(key_planes.at(i));
            }
        }
        return;
    }
    
    vec_int_1d key_planes_append(key_planes);
    key_planes_append.push_back(curr_root->left->height - 1); // Left child and right child will be at same height, using left as an indicator
    
    this->__selectPlane(planes, bias, data, radius_fraction, curr_root->left, key_planes_append);
    this->__selectPlane(planes, bias, data, radius_fraction, curr_root->right, key_planes_append);
    
}

void HammingGraph::__fillPlanes(Node* curr_root, vec_int_1d key_planes){
    
    if(curr_root->is_leaf){
        curr_root->important_planes.insert(curr_root->important_planes.begin(), key_planes.begin(), key_planes.end());
        return;
    }
    
    vec_int_1d key_planes_append(key_planes);
    key_planes_append.push_back(curr_root->left->height - 1); // Left child and right child will be at same height, using left as an indicator
    
    this->__fillPlanes(curr_root->left, key_planes_append);
    this->__fillPlanes(curr_root->right, key_planes_append);
    
}

void HammingGraph::__fillNext(Node* curr_root, Node* m_partition){
      
    int height;
    
    if(curr_root->is_leaf || this->path.at(curr_root->left->height - 1) == 0){
        m_partition->neighborhood_partitions.push_back(curr_root);
        return;
    }
    
    height = curr_root->left->height - 1; // Left child and right child will be at same height, using left as an indicator
    
    if(this->path.at(height) == 1){
        if(this->partition_code.at(height) == curr_root->left->key)
            this->__fillNext(curr_root->left, m_partition);
        else if(this->partition_code.at(height) == curr_root->right->key)
            this->__fillNext(curr_root->right, m_partition);
    }
    
    if(this->path.at(height) == 2){
        if(this->partition_code.at(height) == curr_root->left->key)
            this->__fillNext(curr_root->right, m_partition);
        else if(this->partition_code.at(height) == curr_root->right->key)
            this->__fillNext(curr_root->left, m_partition);
    }
    
}

void HammingGraph::__createGraph(Node* curr_root){
    
    int height;
    
    if (curr_root->is_leaf){
        
        for(int i=0; i< curr_root->important_planes.size(); i++){
            this->path.at(curr_root->important_planes.at(i)) = 2;
            this->__fillNext(this->root, curr_root);
            this->path.at(curr_root->important_planes.at(i)) = 1;
        }
        
        return;
    }
    
    height = curr_root->left->height - 1; // Left child and right child will be at the same height. Using left as an indicator
    
    this->path.at(height) = 1; 
    
    this->partition_code.at(height) = curr_root->left->key;
    this->__createGraph(curr_root->left);
    
    this->partition_code.at(height) = curr_root->right->key;
    this->__createGraph(curr_root->right);
    
    this->path.at(height) = 0;
    this->partition_code.at(height) = -1;
    
}

void HammingGraph::__resetIdentifiers(Node* curr_root, int& count){
        
    curr_root->identifier = count;
    count++;
    
    if(curr_root->is_leaf) return;
    this->__resetIdentifiers(curr_root->left, count);
    this->__resetIdentifiers(curr_root->right, count);
    
}

map_str_int HammingGraph::optimize(const vec_flt_2d& weights, const vec_flt_1d& bias, const vec_flt_2d& data, bool select_plane, float radius_fraction){
    
    map_str_int time_map;
    
    if(!this->is_compressed){
        std::cout << "Tree not compressed, compress it first" << std::endl;
        return time_map;
    }
    
    if(this->is_optimized){
        std::cout << "Already optimized" << std::endl;
        return time_map;
    }
    
    int time_consumed = 0;
    int prec_power = MY_MICROSEC; //Specifies returned time is in microsecond.
    int node_count = 0;

    auto start = std::chrono::high_resolution_clock::now();
    if(select_plane){
        this->__selectPlane(weights, bias, data, radius_fraction, this->root, vec_int_1d());
    }
    else{
        this->__fillPlanes(this->root, vec_int_1d());
    }
    
    this->path.resize(this->n_bits);
    this->partition_code.resize(this->n_bits);
    
    std::fill(this->path.begin(), this->path.end(), 0);
    std::fill(this->partition_code.begin(), this->partition_code.end(), -1);
    
    this->__createGraph(this->root);
    this->__resetIdentifiers(this->root, node_count);
    this->n_nodes = node_count;
    this->is_optimized = true;
    this->path.clear();
    this->partition_code.clear();
    
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start).count();
    
    if(duration > MY_MICRO_SEC_PREC){
        duration = duration/MY_PREC;
        prec_power = MY_MILLISEC; //Specifies returned time is in milliseconds.
    }
    
    if(prec_power == MY_MILLISEC && duration > MY_MILLI_SEC_PREC){
        duration = duration/MY_PREC;
        prec_power = MY_SEC; //Specifies returned time is in seconds.
    }
    
    time_consumed = static_cast<int>(duration);
    
    time_map["time"] = time_consumed;
    time_map["prec"] = prec_power;
    
    return time_map;
    
}

void HammingGraph::__printGraph(Node* curr_root, vec_str_1d& value){
    
    std::stringstream ss;
    
    if(curr_root != nullptr){
        
        if(curr_root->is_leaf){
            
            ss << curr_root->identifier;
            ss << " [label=\"";
            ss << curr_root->identifier;
            ss << "\nK ";
            ss << curr_root->key;
            ss << "\nH ";
            ss << curr_root->height;
            ss << "\nPID ";
            ss << curr_root->partition_id;
            ss << "\n";
            ss << join<int>(curr_root->important_planes, '|');
            ss << "\"];\n";
            
            
            for(int i=0; i<curr_root->neighborhood_partitions.size(); i++){
                ss << curr_root->identifier;
                ss << "->";
                ss << curr_root->neighborhood_partitions.at(i)->identifier;
                ss << " [color=red];\n";
            }
            
            value.push_back(ss.str());
                        
        }
        else{
            ss << curr_root->identifier;
            ss << "->";
            ss << curr_root->left->identifier;
            ss << ";\n";
            ss << curr_root->identifier;
            ss << "->";
            ss << curr_root->right->identifier;
            ss << ";\n";
            ss << curr_root->identifier;
            ss << " [label=\"";
            ss << curr_root->identifier;
            ss << "\nK ";
            ss << curr_root->key;
            ss << "\nH ";
            ss << curr_root->height;
            ss << "\"];\n";
            
            value.push_back(ss.str());
                        
            this->__printGraph(curr_root->left, value);
            this->__printGraph(curr_root->right, value);
            
        }
        
    }
}

std::string HammingGraph::printGraph(){
    
    if(!this->is_optimized){
        std::cout << "Graph not constructed yet. Optimize the tree to construct graph" << std::endl;
        return "";
    }
    
    vec_str_1d values;
    values.push_back("digraph G {");
    this->__printGraph(this->root, values);
    values.push_back("}");
    return join<std::string>(values, '\n');
    
}