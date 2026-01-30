/*
 * Copyright (C) 2023 - All Rights Reserved
 *
 * This file is part of CommonAssignmentAvlSearch
 *
 * CommonAssignmentAvlSearch   is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * CommonAssignmentAvlSearch   is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with CommonAssignmentAvlSearch . If not, see <http://www.gnu.org/licenses/>.
 *
 * Course: High Performance Computing 2022/2023
 *
 * Lecturer: Francesco Moscato	fmoscato@unisa.it
 *
 * Student: Molinario Angelo 0622702311 a.molinario3@studenti.unisa.it
 *
 *
 *
 * This file contain the implementation of the TData.h file
 *
 * 
 */

#include "../Headers/TData.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

/**
 * @brief Function that create a Data structure given a key and its value.
 * 
 * @param key Pointer to a string containing the key.
 * @param value Value associated with the key
 * 
 * @return Return a pointer to the created Data
*/
Data *createData(char *key, int value){
        
    Data *data = (Data*) malloc(sizeof(Data));  
    #ifdef FLOAT_KEY  
        data->key = atof(key);
    #else
        data->key = atoi(key);
    #endif
    data->value = value;
    return data;    
}


/**
 * @brief Function that verifies if two data are equals.
 * 
 * @param data1 First data to verify
 * @param data2 Second data to verify
 * 
 * @return true if the two data are equal, false otherwise
 * 
*/
bool dataEqual(Data *data1, Data *data2){        
    return data1->key == data2->key;    
}


/**
 * @brief Function that verifies if the first Data is greater than the second.
 * 
 * @param data1 First Data to verify
 * @param data2 Second Data to verify
 * 
 * @return Return true if the first Data is greater than the second, false otherwise
 * 
*/
bool dataGreater(Data *data1, Data *data2){
    return data1->key > data2->key;    
}

/**
 * @brief Function that verifies if the first Data is lesser than the second.
 * 
 * @param data1 First Data to verify
 * @param data2 Second Data to verify
 * 
 * @return Return true if the first Data is lesser than the second, false otherwise
 * 
*/
bool dataLess(Data *data1, Data *data2){                    
    return data1->key < data2->key;                
}

/**
 * @brief Function that updates the value of a Data
 * 
 * @param data Data to be updated
 * @param value New Data value
 *  
*/
void updateValue(Data *data, int value){
    data->value = value;
}

/**
 * @brief Function that print a Data
 * 
 * @param data Data to print 
 *  
 * 
*/
void printData(Data *data){
    #ifdef FLOAT_KEY 
        printf("(%.4f,%d)", data->key, data->value);    
    #else
        printf("(%d,%d)", data->key, data->value);    
    #endif
}

/**
 * @brief Function that given a Data return a string representation of it.
 * 
 * @param data Pointer to Data of interest

 * 
 * @return Return a string representation of a Data in the format (key, value)
 * 
*/
char * get_data_info(Data *data){
    char *string = (char *) malloc(sizeof(char) * 100);
    #ifdef FLOAT_KEY 
        sprintf(string, "(%0.4f,%d)", data->key, data->value);    
    #else
        sprintf(string, "(%d,%d)", data->key, data->value);    
    #endif
    return string;        
}