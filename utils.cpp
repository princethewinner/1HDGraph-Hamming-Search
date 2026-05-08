/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   utils.cpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 11:16 AM
 */

#include "utils.hpp"
#include <string>

int getHamDist(std::string str1, std::string str2){
    
    int ham_dist = 0;
    
    //Assuming str1 and str2 are of same size
    
    int size = str1.size();
    
    for(int i=0; i<size; i++){
        if(str1.at(i) != str2.at(i)){
            ham_dist++;
        }
    }
    
    return ham_dist;
}

void scaleTime(long long& duration, int& prec_power){

    if(duration > MY_MICRO_SEC_PREC){
        duration = duration/MY_PREC;
        prec_power = MY_MILLISEC;
    }
    
    if(prec_power == MY_MILLISEC && duration > MY_MILLI_SEC_PREC){
        duration = duration/MY_PREC;
        prec_power = MY_SEC;
    }
}

/*void selectTop(const std::string key, int n_bits, int n_neighbors, list_int_1d& retrieved_values, const vec_str_1d& codebook, vec_int_1d& nn_index){
    
    //vec_lst_int_1d ham_dist(n_bits+1); // Size of this container is equal to max possible hamming distance.       
    vec_int_2d ham_dist(n_bits+1);
    
    for(list_int_1d::iterator it = retrieved_values.begin(); it != retrieved_values.end(); ++it){
        int hd = getHamDist(codebook.at(*it), key);
        ham_dist.at(hd).push_back(*it);
    }

    int tc = 0;

    for(int j=0; j<n_bits + 1; j++){

        int cont_size = ham_dist.at(j).size();
        if(cont_size > 0){
            if(tc + cont_size <= n_neighbors){                    
                //for(list_int_1d::iterator it = ham_dist.at(j).begin(); it != ham_dist.at(j).end(); ++it){
                //    nn_index.at(tc) = *it;
                //    tc++;
                //}
                for(int i=0; i<ham_dist.at(j).size(); i++){
                    nn_index.at(tc) = ham_dist.at(j).at(i);
                    tc++;
                }
            }
            else{
                int diff = n_neighbors - tc;
                //for(list_int_1d::iterator it = ham_dist.at(j).begin(); it != ham_dist.at(j).end() && diff > 0; ++it){
                //    nn_index.at(tc) = *it;
                //    tc++;
                //    if(tc == n_neighbors)break;
                //}
                for(int i=0; i<diff; i++){
                    nn_index.at(tc) = ham_dist.at(j).at(i);
                    tc++;
                }
                break;
            }
        }
    }
    
}*/

void selectTop(const std::string& key, int n_bits, int n_neighbors, const vec_int_1d& retrieved_values, const vec_str_1d& codebook, vec_int_1d& nn_index){
    
    //vec_lst_int_1d ham_dist(n_bits+1); // Size of this container is equal to max possible hamming distance.       
    vec_int_2d ham_dist(n_bits+1);
    
    //for(list_int_1d::iterator it = retrieved_values.begin(); it != retrieved_values.end(); ++it){
    //    int hd = getHamDist(codebook.at(*it), key);
    //    ham_dist.at(hd).push_back(*it);
    //}
    for(int i=0; i<retrieved_values.size(); i++){
        int hd = getHamDist(codebook.at(retrieved_values.at(i)), key);
        ham_dist.at(hd).push_back(retrieved_values.at(i));
    }

    int tc = 0;

    for(int j=0; j<n_bits + 1; j++){

        int cont_size = ham_dist.at(j).size();
        if(cont_size > 0){
            if(tc + cont_size <= n_neighbors){                    
                //for(list_int_1d::iterator it = ham_dist.at(j).begin(); it != ham_dist.at(j).end(); ++it){
                //    nn_index.at(tc) = *it;
                //    tc++;
                //}
                for(int i=0; i<ham_dist.at(j).size(); i++){
                    nn_index.at(tc) = ham_dist.at(j).at(i);
                    tc++;
                }
            }
            else{
                int diff = n_neighbors - tc;
                //for(list_int_1d::iterator it = ham_dist.at(j).begin(); it != ham_dist.at(j).end() && diff > 0; ++it){
                //    nn_index.at(tc) = *it;
                //    tc++;
                //    if(tc == n_neighbors)break;
                //}
                for(int i=0; i<diff; i++){
                    nn_index.at(tc) = ham_dist.at(j).at(i);
                    tc++;
                }
                break;
            }
        }
    }
    
}