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
 *
 * This file is the TData file header to define the type of data used in the Node
 *
 */

#ifndef T_DATA
#define T_DATA

#include <stdbool.h>


       
/**
 * @brief Definition of the Data Structure. The type of the Key is determined at compilation
 * time. If the file is compiled with the FLAG -DFLOAT_KEY then the key will be a float, if no
 * flags is specified then the key is assumed to be an integer.
 */
struct TData {        
    #ifdef FLOAT_KEY
        float key;    
    #else
        int key;
    #endif
    int value;
};
typedef struct TData Data;

/* Function signature */
Data *createData(char *, int);
bool dataEqual(Data *data1, Data *data2);
bool dataGreater(Data *data1, Data *data2);
bool dataLess(Data *data1, Data *data2);
char * get_data_info(Data *data);
void updateValue(Data *, int value);
void printData(Data *data);

#endif