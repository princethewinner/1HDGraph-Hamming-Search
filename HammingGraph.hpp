/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   HammingGraph.hpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 7:40 PM
 */

#ifndef HAMMINGGRAPH_HPP
#define HAMMINGGRAPH_HPP

#include "declerations.hpp"
#include "HammingTreeCompress.hpp"


class HammingGraph : public HammingTreeCompress{
    
    protected: bool is_optimized;
    private: vec_int_1d path;
    private: vec_chr_1d partition_code;
    
    public: HammingGraph(vec_int_1d bitorder, bool store_codebook) : HammingTreeCompress(bitorder, store_codebook){
        this->is_optimized = false;
    }
    public: ~HammingGraph(){}
    
    public: map_str_int optimize(const vec_flt_2d& weights, const vec_flt_1d& bias, const vec_flt_2d& data, bool select_plane, float radius_fraction);
    public: std::string printGraph();
    
    private: void __selectPlane(const vec_flt_2d& planes, const vec_flt_1d& bias, const vec_flt_2d& data, float radius_fraction, Node * curr_root, vec_int_1d key_planes);
    private: void __fillPlanes(Node * curr_root, vec_int_1d key_planes);
    private: void __fillNext(Node * curr_root, Node * m_partition);
    private: void __createGraph(Node * curr_root);
    private: void __printGraph(Node * curr_root, vec_str_1d& values);
    private: void __resetIdentifiers(Node * curr_root, int& count);
    
};

#endif /* HAMMINGGRAPH_HPP */

