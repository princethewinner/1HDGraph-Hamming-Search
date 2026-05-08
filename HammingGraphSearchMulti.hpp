/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/*
 * File:   HammingGraphSearchMulti.hpp
 * Author: aashi & prashant
 *
 * Created on 10 August, 2019, 12:39 AM
 */

#ifndef HAMMINGGRAPHSEARCHMULTI_HPP
#define HAMMINGGRAPHSEARCHMULTI_HPP

#include "declerations.hpp"
#include "HammingGraphSearch.hpp"
#include "utils.hpp"
#include <vector>
#include <map>
#include <string>

class HammingGraphSearchMulti{

    public: vec_int_2d bitorder;

    private: int n_trials;
    private: int n_bits;
    private: std::vector<HammingGraphSearch *> graph;
    private: bool is_compressed;
    private: bool is_optimized;
    private: int seed;
    private: vec_str_1d codebook;

    public: HammingGraphSearchMulti(int n_trials, int seed);
    public: ~HammingGraphSearchMulti();

    public: map_str_vec_int_1d insertMulti(const vec_str_1d& keylist, const vec_int_1d& vallist);
    public: map_str_vec_int_1d compress();
    public: map_str_vec_int_1d optimize(const vec_flt_2d& weights, const vec_flt_1d& bias, const vec_flt_2d& data, bool select_plane, float radius_fraction);
    public: map_str_vec_int_2d search(const vec_str_1d& keys, int min_nn, int start_mutate);

    public: vec_str_1d printTree();
    public: vec_str_1d printGraph();
    public: vec_str_2d keyInTree();

};

#endif /* HAMMINGGRAPHSEARCHMULTI_HPP */

