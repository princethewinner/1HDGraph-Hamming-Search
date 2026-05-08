/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   Node.hpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 10:12 AM
 */

#ifndef NODE_HPP
#define NODE_HPP

#include <vector>
#include <string>

class Node{
    
    public: int identifier;
    public: int partition_id;
    public: char key;
    public: Node* left;
    public: Node* right;
    public: std::vector<int> data;
    public: bool is_leaf;
    public: int height;
    public: std::vector<Node*> neighborhood_partitions;
    public: std::vector<int> important_planes;
    public: int search_status;
    public: bool visited;
    
    private: bool default_key;
    
    //Member functions
    public: Node();
    public: Node(int identifier, char key, int height);
    public: bool isDefaultKey();

};


#endif /* NODE_HPP */

