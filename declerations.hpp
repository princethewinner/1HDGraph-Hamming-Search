/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/* 
 * File:   declerations.hpp
 * Author: aashi & prashant
 *
 * Created on 9 August, 2019, 10:32 AM
 */

#ifndef DECLERATIONS_HPP
#define DECLERATIONS_HPP

#include <vector>
#include <map>
#include <list>
#include <set>
#include <unordered_set>

#define MY_MICRO_SEC_PREC 1000000000
#define MY_MILLI_SEC_PREC 1000000
#define MY_SEC_PREC 1000
#define MY_PREC 1000

#define MY_MICROSEC 6
#define MY_MILLISEC 3
#define MY_SEC 0

typedef std::vector<int>                                                            vec_int_1d;
typedef std::vector<std::vector<int>>                                               vec_int_2d;
typedef std::vector<float>                                                          vec_flt_1d;
typedef std::vector<std::vector<float>>                                             vec_flt_2d;
typedef std::vector<char>                                                           vec_chr_1d;
typedef std::vector<std::string>                                                    vec_str_1d;
typedef std::vector<std::vector<std::string> >                                      vec_str_2d;
typedef std::vector<std::list<int> >                                                vec_lst_int_1d;
typedef std::vector<std::set<int> >                                                 vec_set_int_1d;
typedef std::vector<std::unordered_set<int> >                                       vec_uset_int_1d;

typedef std::map<std::string, int>                                                  map_str_int;
typedef std::map<std::string, std::vector<std::vector<int> > >                      map_str_vec_int_2d;
typedef std::map<std::string, std::vector<int> >                                    map_str_vec_int_1d;

typedef std::list<int>                                                              list_int_1d;

typedef std::set<int>                                                               set_int;
typedef std::unordered_set<int>                                                     uset_int;

#endif /* DECLERATIONS_HPP */

