/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   Node.cpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 10:18 AM
 */

#include "Node.hpp"

Node::Node(){
    this->identifier = 0;
    this->partition_id = -1;
    this->key = 0x2d;
    this->is_leaf = false;
    this->height = 0;
    this->left = nullptr;
    this->right = nullptr;
    this->default_key = true;
    this->search_status = 0;
    this->visited = false;
}

Node::Node(int identifier, char key, int height){
    this->identifier = identifier;
    this->key = key;
    this->height = height;
    
    this->is_leaf = false;
    this->left = nullptr;
    this->right = nullptr;
    
    this->default_key = false;
    this->partition_id = -1;
    
    this->search_status = 0;
    this->visited = false;
}

bool Node::isDefaultKey(){
    return this->default_key;
}