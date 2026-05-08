/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   utils.hpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 10:12 AM
 */

#ifndef UTILS_HPP
#define UTILS_HPP

#include "declerations.hpp"

#include <string>
#include <vector>
#include <sstream>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <numeric>
#include <random>

int getHamDist(std::string str1, std::string str2);
void scaleTime(long long& duration, int& prec_power);
//void selectTop(const std::string key, int n_bits, int n_neighbors, list_int_1d& retrieved_values, const vec_str_1d& codebook, vec_int_1d& nn_index);
void selectTop(const std::string& key, int n_bits, int n_neighbors, const vec_int_1d& retrieved_values, const vec_str_1d& codebook, vec_int_1d& nn_index);

template<typename T>
std::string join(const std::vector<T>& v, char delimiter){
    
    std::stringstream ss;
    for(int i=0; i<v.size(); i++){
        if(i != 0){
            ss << delimiter;
        }
        ss << v.at(i);
    }
    
    return ss.str();

}

template<typename T>
void printVec(const std::vector<T>& v){
    for(int i=0; i<v.size(); i++){
        std::cout << v.at(i) << " ";
    }
    std::cout << std::endl;
}

template<typename T>
void printVec(const std::vector<std::vector<T> >& v){
    
    for(int i=0; i<v.size(); i++){
        for(int j=0; j<v.at(i).size(); j++){
            std::cout << v.at(i).at(j) << " ";
        }
        std::cout << std::endl;
    }
}

template<typename T>
vec_flt_2d normalize(const std::vector<std::vector<T> >& v){
    
    T sq_sum;
    float sqrt_sum;
    vec_flt_2d normalized_vector(v.size());
    
    for(int i=0; i<v.size(); i++){
        
        sq_sum = 0;
        for(int j=0; j<v.at(i).size(); j++){
            sq_sum += (v.at(i).at(j) * v.at(i).at(j));
        }
        
        sqrt_sum = std::sqrt(static_cast<float>(sq_sum));
        
        normalized_vector.at(i).resize(v.at(i).size());
        for(int j=0; j<v.at(i).size(); j++){
            normalized_vector.at(i).at(j) = v.at(i).at(j)/sqrt_sum;
        }
        
    }
    
    return normalized_vector;
    
} 

template<typename T>
float norm(const std::vector<T>& v){
    
    int vec_size = v.size();
    
    float n = 0;
    
    for(int i=0; i<vec_size; i++){
        n += (v.at(i) * v.at(i));
    }
    
    return static_cast<float>(std::sqrt(n));
    
}

template <typename T>
std::vector<T> mean_array_axis0(const std::vector<std::vector<T> >& v, const vec_int_1d& index){
    
    int n_index = index.size();
    int n_dims = v.at(0).size();
    
    std::vector<T> mean(n_dims, 0);
    
    for(int i=0; i<n_dims; i++){
        for(int j=0; j<n_index; j++){
            mean.at(i) += v.at(index.at(j)).at(i);
        }
        mean.at(i) /= n_index;
    }
    
    return mean;
}

template <typename T>
T dot(const std::vector<T>& vec1, const std::vector<T>& vec2){
    
    int vec_size = vec1.size();
    T dt = 0;
    
    for(int i=0; i<vec_size; i++){
        dt += (vec1.at(i) * vec2.at(i));
    }
    
    return dt;
    
}

template <typename T>
void mean_std(const std::vector<T>& v, T& mean, T& stdev){
    
    T sumx = 0;
    T sum2x = 0;
    T diff = 0;
    
    int vec_size = v.size();
    
    for(int i=0; i<vec_size; i++){
        sumx += v.at(i);
    }
    mean = sumx/vec_size;
    
    for(int i=0; i<vec_size; i++){
        diff = v.at(i) - mean;
        sum2x += (diff * diff);
    }
    
    stdev = static_cast<float>(std::sqrt(sum2x/(vec_size)));
    
}

template<typename T>
std::vector<std::vector<T> > shuffle(std::vector<T> v, unsigned int seed, int trials){
    
    std::mt19937 rng(seed);
    std::vector<std::vector<T> > shuffled_vectors(trials);
    
    for(int i=0; i<trials; i++){
        std::shuffle(v.begin(), v.end(), rng);
        shuffled_vectors.at(i).insert(shuffled_vectors.at(i).begin(), v.begin(), v.end());
    }
    return shuffled_vectors;
}


#endif /* UTILS_HPP */

