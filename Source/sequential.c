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
 * This file contains the implementation of a sequential search algorithm.
 * There are two search algorithms: the binary search algorithm and the exhaustive
 * search algorithm.
 *
 * 
 */

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <time.h>

#include "../Headers/AvlTree.h"
#include "../Headers/TNode.h"
#include "../Headers/TData.h"

/** Path al file di Log */
#define LOG_FILE "./Log/sequential.txt"

/**
 * @brief Utility function that write a message to the log file.
 * 
 * @param msg The message to write
 * 
*/
void write_to_log(char *msg){
    FILE *file = fopen(LOG_FILE,"a");
    if(file != NULL){
        fprintf(file, "%s\n", msg);
        fclose(file);
    }
}


AvlNode * binary_tree_search(AvlTree* tree, Data *data);
AvlNode * sequential_search(AvlTree *tree, Data *data);
double compute_time(struct timespec start, struct timespec end);


int main(int argc, char *argv[]) {
    if(argc < 4){
        fprintf(stderr, "Usage:\n\t%s <file_to_read> <Key to find> <optimization level>\n",argv[0]);
        exit(EXIT_FAILURE);
    }
    if((atoi(argv[3])<0) && (atoi(argv[3])>3)){
        fprintf(stderr, "Optimization level must be a value between 0 and 3\n");
        exit(EXIT_FAILURE);
    }
    /* Definition of the variables for time evaluation */
    struct timespec start, end, total_start, total_end;
    double creation_time, total_time,binary_search_time,search_time;    
    const char *input_filename = argv[1];    
    char *key_to_search = argv[2];    
    AvlNode * sequential_foundNode;
    AvlNode * binary_foundNode;

    /* Get the current clock time for the */
    clock_gettime(CLOCK_MONOTONIC, &total_start);

    /* 
     * Creation of the Data to search in the tree.
     * (The search is done on the key's data so we can set the value of data arbitrarily)
    */
    Data data_to_search = *createData(argv[2], 0);

    /* create a new tree by reading data from the input file and record the time required for the tree creation. */
    clock_gettime(CLOCK_MONOTONIC, &start);
    AvlTree *tree = loadTreeFromFile(input_filename, LOG_FILE);       
    clock_gettime(CLOCK_MONOTONIC, &end);
    creation_time = compute_time(start,end);

    /* perform an exhaustive search on the tree and record the time required for the search. */
    
    clock_gettime(CLOCK_MONOTONIC, &start);
    sequential_foundNode = sequential_search(tree, &data_to_search);
    clock_gettime(CLOCK_MONOTONIC, &end);    
    search_time = compute_time(start,end);


    /*  perform the binary search on the tree and record the time required for the search. */
    clock_gettime(CLOCK_MONOTONIC, &start);
    binary_foundNode = binary_tree_search(tree, &data_to_search);
    clock_gettime(CLOCK_MONOTONIC, &end);
    binary_search_time = compute_time(start,end);


    if(nodeEqual(sequential_foundNode,binary_foundNode)){
        char *str = (char *) malloc(sizeof(char)*300);        
        sprintf(str, "[+] %s", get_data_info(&sequential_foundNode->data));
        write_to_log(str);
        free(str);
    }else{
        char *str = (char *) malloc(sizeof(char)*300);       
        sprintf(str, "[+] Nodo non trovato");
        write_to_log(str);        
        free(str);
    }    
 

    clock_gettime(CLOCK_MONOTONIC, &total_end);    
    total_time = compute_time(total_start, total_end);

    /* Definition of the output file based on the specified optimization level */
    char *output_file = (char *)malloc(sizeof(char)*500);            
    #ifdef FLOAT_KEY
        sprintf(output_file,"./Result/RawData/opt%s/float/size_%d.csv",argv[3],*(*tree)->node_count);
    #else
        sprintf(output_file,"./Result/RawData/opt%s/int/size_%d.csv",argv[3],*(*tree)->node_count);
    #endif  
/* Genereation of the string to write in the result file */
    char *result = (char *) malloc(sizeof(char)*1000);
    sprintf(result,"B_Sequential;0;0;0;%0.9f;%0.9f;%0.9f;0.00;0.00", total_time, creation_time, binary_search_time);    
    FILE *f = fopen(output_file,"a");
    if(f == NULL){
        char *str = (char *) malloc(sizeof(char)*300);       
        sprintf(str,"[-] Errore nell'apertura del file");
        write_to_log(str);
        free(str);
        free(result);
        free(output_file);            
        destroyAvlTree(tree);
        exit(EXIT_FAILURE);
    }
    fprintf(f,"%s\n",result);
    sprintf(result,"E_Sequential;0;0;0;%0.9f;%0.9f;%0.9f;0.00;0.00", total_time, creation_time, search_time);
    fprintf(f,"%s\n",result);
    fclose(f);

    /* Free allocated memory */    
    
    free(result);
    free(output_file);            
    destroyAvlTree(tree);
    return 0;
}


/**
 * @brief Function that performs binary search on a tree. The search ends when the node 
 *        is found or when a leaf is reached.
 * 
 * @param tree Pointer to the tree to be searched
 * @param data Pointer to the data to be searched
 * 
 * @return Pointer to the found node that contains the data, NULL otherwise.
 * 
*/
AvlNode * binary_tree_search(AvlTree *tree, Data *data){
    if(*tree==NULL) return NULL;
    AvlNode *current;
    current = *tree;    
    while(current != NULL){
        if(dataEqual(createData("20",0),createData("20",0))){
            return current;
        }
        if (dataGreater(data, &current->data)){            
            current = current->right;
        }else{            
            current = current->left;
        }
    }    
    return NULL;
}

/**
 * @brief Function responsible for performing an exhaustive search on the tree. The search terminates when all 
 *        nodes of the tree have been visited or when the data is found.
 * 
 * @param tree Pointer to the tree to be searched
 * @param data Pointer to the data to be searched
 * 
 * @return Pointer to the found node that contains the data, NULL otherwise.
 * 
*/
AvlNode * sequential_search(AvlTree *tree, Data *data){
    if(*tree == NULL) return NULL;
    if(dataEqual(&(*tree)->data,data)) return *tree;
    AvlNode *found;
    found = sequential_search(&(*tree)->left, data);
    if(found !=NULL)
        return found;
    found = sequential_search(&(*tree)->right, data);
    return found;
}

/**
 * @brief The function takes two timespec struct as input and calculates the time elapsed
 *        from start to end in seconds with precision to nanoseconds.
 * 
 * @param start start time 
 * @param end end time
 * 
 * @return Elapsed time in seconds with nanosecond precision from start to end.
*/
double compute_time(struct timespec start, struct timespec end){
    long nanoseconds;
    double seconds;
    seconds = difftime(end.tv_sec, start.tv_sec);
    nanoseconds = end.tv_nsec - start.tv_nsec;
    return  (seconds + nanoseconds / 1.0e9);        
}