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
 * This file contains the implementation the CUDA_OMP parallel version of the search algorithm
 *
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <omp.h>

extern "C" {
    #include "../Headers/TNode.h"
    #include "../Headers/AvlTree.h"
    #include "../Headers/TData.h"
}

/** Path to the log file */
#define LOG_FILE "./Log/cuda_log.txt"

/** Macro that define the cuda check error logic*/
#define CHECK_CUDA_ERROR(VAR) { \
    cudaError_t _m_cudaStat = VAR; \
    if(cudaSuccess != _m_cudaStat) { \
        char msg[700]; \
        snprintf(msg, sizeof(msg), "\nCUDA_ERROR: %s in file %s line %d\n", cudaGetErrorString(_m_cudaStat), __FILE__, __LINE__); \
        write_to_log(msg); \
        exit(1); \
    } \
};

/**
 * @brief Function that writes a message to the LOG_FILE.
 * 
 * @param msg Message to write to the file.
 * 
*/
void write_to_log(char *msg) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        fprintf(file, "%s\n", msg);
        fclose(file);
    }
}

void sequential_linearization(AvlTree *root, AvlNode *array, int *index);
void createSubTree(AvlTree *root, AvlNode *array, int *array_index, AvlNode **subRoot, int *subRoot_index, int depth, int level_to_cut);
AvlNode *parallel_linearization(AvlTree *root, int tree_size, int thread);
AvlNode *binaryTreeSearch(AvlTree *root, Data *data);
AvlNode *bynary_search(AvlTree *tree, Data *data_to_search);
double compute_time(struct timespec start, struct timespec end);

/**
 * @brief Cuda Kernel
 * 
 * @param arrayTree linearized tree
 * @param result found node
 * @param data data to search
*/
__global__ void search_data(AvlNode *arrayTree, AvlNode *result, Data data) {
    int i = blockDim.x * blockIdx.x + threadIdx.x;
    if (data.key == arrayTree[i].data.key)
        *result = arrayTree[i];
}

int main(int argc, char *argv[]) {  
    if (argc < 5){
        fprintf(stderr, "Usage: %s  <block size> <numero thread> <Data to find> <input file> <optimization>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    if (atoi(argv[1]) <= 0){
        fprintf(stderr, "La dimensione del blocco deve essere > 0\n");
        exit(EXIT_FAILURE);
    }
    if (atoi(argv[2]) <= 0){
        fprintf(stderr, "Il numero di thread deve essere >=1\n");
        exit(EXIT_FAILURE);
    }
    if (atoi(argv[5]) > 3 || (atoi(argv[5]) < 0)){
        fprintf(stderr, "Optimization level must be between 0 and 3\n");
        exit(EXIT_FAILURE);
    }
    int blockSize = atoi(argv[1]);
    const char *filename  = argv[4]; // Name of the file containing the tree data
    int numThread = atoi(argv[2]);
    Data  data_to_search = *createData(argv[3],0);
    struct timespec start, end, total_start, total_end;
    cudaEvent_t start_cuda, stop_cuda;
    double creation_time, linearization_time, total_time, transfer_time=0,kernel_time, seconds;
    long nseconds;

    clock_gettime(CLOCK_MONOTONIC, &total_start);

    clock_gettime(CLOCK_MONOTONIC, &start);
    AvlTree *tree = loadTreeFromFile(filename, LOG_FILE);
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    seconds = difftime(end.tv_sec, start.tv_sec);
    nseconds = end.tv_nsec - start.tv_nsec;
    creation_time = seconds +nseconds / 1.0e9;

    int tree_size = *(*tree)->node_count; // Number of nodes present in the tree

    clock_gettime(CLOCK_MONOTONIC, &start);
    AvlNode *linearTree = parallel_linearization(tree,tree_size,numThread);
    clock_gettime(CLOCK_MONOTONIC, &end);
    seconds = difftime(end.tv_sec, start.tv_sec);
    nseconds = end.tv_nsec - start.tv_nsec;
    linearization_time = seconds +nseconds / 1.0e9;
    
    
    AvlNode *foundNode = (AvlNode*) malloc(sizeof(AvlNode));
    // Device memory allocation
    AvlNode *cudaLinearTree;
    AvlNode *cudaResult;
    CHECK_CUDA_ERROR(cudaMalloc((void **)&cudaLinearTree, tree_size*sizeof(AvlNode)));
    CHECK_CUDA_ERROR(cudaMalloc((void **)&cudaResult, sizeof(AvlNode)));

    // Move the tree to the device memory

    CHECK_CUDA_ERROR(cudaEventCreate(&start_cuda));
    CHECK_CUDA_ERROR(cudaEventCreate(&stop_cuda));
    CHECK_CUDA_ERROR(cudaEventRecord(start_cuda, 0));

    CHECK_CUDA_ERROR(cudaMemcpy(cudaLinearTree, linearTree, sizeof(AvlNode)*tree_size, cudaMemcpyHostToDevice));    
    
    CHECK_CUDA_ERROR(cudaEventRecord(stop_cuda, 0));
    CHECK_CUDA_ERROR(cudaEventSynchronize(stop_cuda));  
    float tmp_time;  
    CHECK_CUDA_ERROR(cudaEventElapsedTime(&tmp_time, start_cuda, stop_cuda));
    transfer_time += tmp_time/1000.f; // convert to seconds
    CHECK_CUDA_ERROR(cudaEventDestroy(start_cuda));
    CHECK_CUDA_ERROR(cudaEventDestroy(stop_cuda));

    // Block size and Grid size definitions
    dim3 block(blockSize);
    dim3 grid((tree_size-1)/block.x +1);

    // Measure the time taken by the GPU to execute the kernel
    
    CHECK_CUDA_ERROR(cudaEventCreate(&start_cuda));
    CHECK_CUDA_ERROR(cudaEventCreate(&stop_cuda));
    CHECK_CUDA_ERROR(cudaEventRecord(start_cuda, 0));
    
    /*
    * Search for a data with a key value passed through the command line.
    */ 

    search_data<<<grid,block>>> (cudaLinearTree, cudaResult, data_to_search);

    CHECK_CUDA_ERROR(cudaEventRecord(stop_cuda, 0));
    CHECK_CUDA_ERROR(cudaEventSynchronize(stop_cuda));    
    CHECK_CUDA_ERROR(cudaEventElapsedTime(&tmp_time, start_cuda, stop_cuda));
    kernel_time = tmp_time/1000.f; // convert to seconds
    CHECK_CUDA_ERROR(cudaEventDestroy(start_cuda));
    CHECK_CUDA_ERROR(cudaEventDestroy(stop_cuda));
        

    // Retrieve the result from the device and move it to the host

    CHECK_CUDA_ERROR(cudaEventCreate(&start_cuda));
    CHECK_CUDA_ERROR(cudaEventCreate(&stop_cuda));
    CHECK_CUDA_ERROR(cudaEventRecord(start_cuda, 0));

    CHECK_CUDA_ERROR(cudaMemcpy(foundNode, cudaResult, sizeof(AvlNode), cudaMemcpyDeviceToHost));
    
    CHECK_CUDA_ERROR(cudaEventRecord(stop_cuda, 0));
    CHECK_CUDA_ERROR(cudaEventSynchronize(stop_cuda));  
    CHECK_CUDA_ERROR(cudaEventElapsedTime(&tmp_time, start_cuda, stop_cuda));
    transfer_time += tmp_time/1000.f; // convert to seconds
    CHECK_CUDA_ERROR(cudaEventDestroy(start_cuda));
    CHECK_CUDA_ERROR(cudaEventDestroy(stop_cuda));
    
// Check that the node found by the device is correct by comparing it with the data calculated by the CPU
    AvlNode *cpu_rusult = bynary_search(tree, &data_to_search);

    if (nodeEqual(foundNode, cpu_rusult)==1) {
        char *msg = (char *) malloc(sizeof(char)*(500));
        sprintf(msg,"[+] Nodo trovato correttamente %s",get_data_info(&foundNode->data));
        write_to_log(msg);                        
        free(msg);
    }else{
        char *msg = (char *) malloc(sizeof(char)*(500));
        sprintf(msg,"[+] Nodo non trovato");
        write_to_log(msg);
        free(msg);
    }


    clock_gettime(CLOCK_MONOTONIC, &total_end);
    seconds = difftime(total_end.tv_sec, total_start.tv_sec);
    nseconds = total_end.tv_nsec - total_start.tv_nsec;
    total_time = seconds +nseconds / 1.0e9;    

// Writing the times to the file
    char *output_file = (char *)malloc(sizeof(char)*500);        
    #ifdef FLOAT_KEY
        sprintf(output_file,"./Result/RawData/opt%s/float/size_%d.csv",argv[5],*(*tree)->node_count);
    #else
        sprintf(output_file,"./Result/RawData/opt%s/int/size_%d.csv",argv[5],*(*tree)->node_count);
    #endif     
    /* Generation of the string to write in the result file */
    char *result = (char *) malloc(sizeof(char)*500);
    sprintf(result,"CUDA_OMP;0;%d;%d;%0.9f;%0.9f;%0.9f;%0.9f;%0.9f\n", numThread, blockSize , total_time, creation_time, kernel_time, transfer_time, linearization_time);
    FILE *f = fopen(output_file,"a");
    if(f == NULL){
        char *msg = (char *) malloc(sizeof(char)*(500));
        sprintf(msg,"[-] Errore nell'apertura del file");
        write_to_log(msg);
        free(msg);
        free(linearTree);
        free(result);
        exit(EXIT_FAILURE);
    }
    fprintf(f,"%s",result);
    fclose(f);


    CHECK_CUDA_ERROR(cudaFree(cudaLinearTree));
    CHECK_CUDA_ERROR(cudaFree(cudaResult));    
    free(linearTree);
    free(result);    
    return 0;
}

/**
 * @brief Function that linearizes a tree by inserting its nodes into an array
 * 
 * @param root Pointer to the tree to be linearized
 * @param array Pointer to the array to store the tree nodes
 * @param index Pointer to the integer representing the index to write in the array
*/
void sequential_linearization (AvlTree *root, AvlNode *array, int *index){
    if(*root==NULL) return;
    array[*index] = **root;
    (*index)+=1;
    sequential_linearization(&(*root)->left, array,index);
    sequential_linearization(&(*root)->right, array,index);
}


/** 
 * @brief Function that divides the original tree into n subtrees corresponding to the subtrees
 *        whose roots are the nodes found at level l of the original tree. Since, during the separation
 *        into subtrees, the nodes that will not be assigned to any thread are already visited, 
 *        we insert those nodes into the array.
 * 
 * @param root Pointer to the tree to take the subtrees from
 * @param array Array to insert the tree nodes
 * @param array_index Index to insert the visited nodes that are not considered subtrees
 * @param subRoot Array to insert the roots of the subtrees
 * @param subRoot_index Index to insert the root of the subtree in the subRoot array
 * @param depth Depth of the node being considered
 * @param level_to_cut Level at which to take the subtrees
 *  
*/

/**
 * @brief Function that, given a tree, an array of nodes, and an array to insert subtrees, populates the array of roots
 * with the number of nodes from a certain level (level_to_cut). To avoid losing the nodes visited but not chosen as subtrees by our function,
 * we insert them into a 'node' array.
 * 
 * @param tree Pointer to the tree from which to take the subtrees.
 * @param node Array to insert the visited nodes that are not chosen as subtrees.
 * @param array_index Index to insert the visited nodes that are not chosen.
 * @param subRoot Array to insert the roots of the subtrees.
 * @param subRoot_index Index to insert the root of the subtree in the 'subRoot' array.
 * @param depth Depth of the node being considered.
 * @param level_to_cut Level at which to take the subtrees. 
 *  
*/

void get_sub_tree(AvlTree *tree, AvlNode *node, int *index, AvlNode **subTree, int *sub_index, int depth, int level_to_cut){
    if(*tree==NULL) return;
    
    if(depth > level_to_cut){
        return;
    }    
    if (depth == level_to_cut){        
        subTree[*(sub_index)] = *tree;
        *(sub_index) += 1;                    
        return;
    }
    node[*index] = **tree;
    (*index)+=1;
    get_sub_tree(&((*tree)->left), node, index, subTree, sub_index, depth+1, level_to_cut);    
    get_sub_tree(&((*tree)->right), node, index, subTree, sub_index, depth+1, level_to_cut);
}


/**
 * @brief Function that linearizes a tree passed as a parameter in a parallel way,
 *        dividing the work among N threads passed as a parameter to the function.
 *        (P.S. The order of nodes within the array is local to the subtrees assigned to the threads.)
 * 
 * @param root Pointer to the tree to linearize
 * @param tree_size Number of nodes in the tree
 * @param thread Number of threads to use for linearizing the tree
 * 
 * @return Returns the pointer to the array containing the linearized tree
 *  
*/
AvlNode * parallel_linearization (AvlTree *root, int tree_size, int thread){
    AvlNode *array = (AvlNode *)malloc(sizeof(AvlNode)*tree_size);
    AvlNode **sub_root = (AvlNode**) malloc(sizeof(AvlNode*)*thread); // array that contains the root of the subtree for each thread
    int depth = 0;
    int sub_index = 0;    // index of sub_root array
    int level_to_cut = log2(thread); // Level at which to retrive the nodes to be inserted into sub_root
    int offset = 0;    
    get_sub_tree(root, array, &offset, sub_root, &sub_index, depth, level_to_cut);    
    
    int index = 0;
    #pragma omp parallel shared(array, offset) private(index) num_threads(thread)
    {                        
        int thread_id = omp_get_thread_num();    
        AvlNode* nodo = sub_root[thread_id];    // Node representing the root of the subtree assigned to the thread

        
/* There is no need to synchronize access to the offset since each thread accesses it in read-only mode */
        index = offset;
/*
 * The loop starts from 0 up to the thread id. The thread with id 0 should start writing from the first available index,
 * so the loop will not be executed for it, while other threads will calculate their own index.
 * (The i-th thread must skip a number of positions equal to the offset value plus the number of nodes that will be inserted by the other threads)
*/

        for (int i=0;i<thread_id;i++){
            index += (*sub_root[i]->node_count);
        }             
         
        sequential_linearization (&nodo, array, &index);
    }        
    free(sub_root);    
    return array;
}

/**
 * @brief Function that performs the binary search on the tree. Used to check the node 
 * found by cuda computation.
 * 
 * @param tree Pointer to the tree structure to be searched
 * @param data_to_search data to search in the tree
 * 
 * @return Pointer to the found node, NULL otherwise
*/
AvlNode *bynary_search(AvlTree *tree, Data *data_to_search){
    if(*tree==NULL) return NULL;
    if(dataEqual(&(*tree)->data, data_to_search)) return *tree;
    if(dataGreater(&(*tree)->data, data_to_search)) 
        return bynary_search(&(*tree)->left, data_to_search);
    return bynary_search(&(*tree)->right, data_to_search);
}

/**
 * @brief The function takes two timespec structs as input and calculates the time elapsed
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