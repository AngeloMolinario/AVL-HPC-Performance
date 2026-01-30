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
 * This file contains the implementation the MPI_OMP parallel version of the search algorithm
 *
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "../Headers/AvlTree.h"
#include "../Headers/TNode.h"
#include "../Headers/TData.h"
#include <mpi.h>
#include <assert.h>
#include <omp.h>

/** Path to the log file */
#define LOG_FILE "./Log/mpi_omp.txt"

/**
 * @brief Function that writes a message to the LOG_FILE.
 * 
 * @param msg Message to write to the file.
 * 
*/
void write_to_log(char *msg){
    FILE *f = fopen(LOG_FILE, "a");
    if(f!=NULL){
        fprintf(f, "%s\n", msg);
        fclose(f);
    }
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

/**
 * @brief Function that creates an array from a tree.
 * 
 * @param tree Tree from which to take the nodes.
 * @param node Array to insert the nodes.
 * @param index Index to perform the insertion.
 * @param size Maximum size of the array.
 * 
*/

void create_heap (AvlTree *tree, AvlNode *node, int index, int size){
    if((*tree!=NULL) && (index<size)){
        node[index] = **tree;     
        create_heap(&(*tree)->left, node, 2*index+1,size);
        create_heap(&(*tree)->right, node, 2*index+2,size);
    }
}

/**
 * @brief Function that adapts the binary search executed on a tree to a heap and invalidates the nodes it considers.
 * 
 * @param node_array Array on which to perform the search.
 * @param index Index containing the root.
 * @param size Size of the array.
 * @param data Data to search for within the array.
 * 
 * @return Index containing the searched data, -1 otherwise.
*/

int binary_heap_search(AvlNode *node_array, int index, int size, Data *data){                
    
    while((index<size) && (isNodeValid(&node_array[index]))){                                           
        invalidateNode(&node_array[index]);
        if(dataEqual(&node_array[index].data,data))
            return index;         
        if(dataGreater(&node_array[index].data,data))  
            index = 2*index + 1;
        else
            index = 2*index + 2;                        
        
    }    
    return -1;
}

/**
 * @brief Function that performs part of a search starting from a leaf and invalidates nodes
    where the searched data cannot possibly be found, leveraging the direction
    indicated by the parent node in the search. The algorithm terminates if it
    reaches the root or a node that has been invalidated. Used in parallel with
    the binary_heap_search algorithm, it allowed, in the best-case scenarios,
    to reduce the search time.

 * @param node_array Array to search on.
 * @param index Index to a tree lea. 
 * @param data Data to search for.
 * 
 * @return Index containing the searched data, -1 otherwise.
*/

int reverse_heap_search(AvlNode *node_array,int index, Data *data){
/*
 * Current direction -> Go left or rithe
 * Last direction -> Last iteration direction
 * parent -> parent of the current node
*/  
   int parent, current_direction, last_direction;
   (dataGreater(&node_array[index].data, data)) ? (last_direction = 0) : (last_direction = 1);
   while((index>0) && (isNodeValid(&node_array[index]))){        
        if(dataEqual(&node_array[index].data, data))        
            return index;   
        parent = (int) (index-1)/2;
        
        if((parent >= 0) && (!isNodeValid(&node_array[parent])==0))
            return -1;

        if(dataGreater(&node_array[parent].data, data)){
            current_direction = 0;            
        }            
        else{
            current_direction = 1; 
        }                
        if((last_direction == -1) || (last_direction == current_direction)){  
            invalidateNode(&node_array[index]);                                  
            index = parent;
            last_direction = current_direction;
        }else{            
            return -1;
        }      
        

   }
}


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

void get_sub_tree(AvlTree *tree, AvlNode *node, int index, AvlNode **subTree, int *sub_index, int depth, int level_to_cut){
    if(*tree==NULL) return;
    
    if(depth > level_to_cut){
        return;
    }    
    if (depth == level_to_cut){        
        subTree[*(sub_index)] = *tree;
        *(sub_index) += 1;                    
        return;
    }
    node[index] = **tree;
    get_sub_tree(&((*tree)->left), node, 2*index+1, subTree, sub_index, depth+1, level_to_cut);    
    get_sub_tree(&((*tree)->right), node, 2*index+2, subTree, sub_index, depth+1, level_to_cut);
}

/**
 * @brief This function is used to create two heaps, one containing all the pointers to the nodes of the array,
 * and the other containing the actual data of the nodes. The function uses OpenMP to parallelize the construction
 * of the two heaps.
 * 
 * @param tree Pointer to the tree structure.
 * @param thread Number of threads to use.
*/

AvlNode* parallal_heaps_creation(AvlTree *tree, int thread){
    
    int max_nodi = (1 << (*tree)->height) -1;  // Maximum number of elements that a tree of height h can have (2^h)-1
    AvlNode *array_node = (AvlNode *) calloc(max_nodi, sizeof(AvlNode));
    /*    
        In an AVL tree, the last two levels might not be complete even though the tree is balanced. 
        For this reason, I initialize the array that should contain that nodes to 0, which, for pointers,
        is equivalent to NULL.
    */    


    /* Parameter initialization to get one sub_tree for each thread and parallelize the heap creation*/    
    AvlNode **sub_root = (AvlNode**) malloc(sizeof(AvlNode*)*thread); // array that contains the root of the subtree for each thread
    int depth = 0;
    int sub_index = 0;    // index of sub_root array
    int level_to_cut = log2(thread); // Level at which to retrive the nodes to be inserted into sub_root    
    
    get_sub_tree(tree,array_node,0,sub_root,&sub_index, depth, level_to_cut);
    
    // I need to jump all the node already inserted by the function and get the index at which each sub_root should start to insert the nodes
    int index = thread - 1;
    
    // Divide the creation of the two array between the thread
    #pragma omp parallel shared(tree, array_node, sub_root, index) num_threads(thread)
    {
        int id = omp_get_thread_num();        
        int local_index = 0; // local index at which to insert the subtree's root
/*
 * Each id corresponds to a subtree of the sub_root array. We need to jump the first num_thread-1 nodes to get the index of the 
 * first subtree in the heap
 */
        
        local_index = index + id;                    
        // Each thread had its own index and subtree so we can crate the heap in parallel
        create_heap(&sub_root[id], array_node, local_index, max_nodi);
    }   

    return array_node; 
}

/**
 * @brief Function that, given the number of threads and the ID rank, computes the number of nodes
 *        to jump to get the index of the subtree associated with the given rank.
 * 
 * @param num_thread Number of threads to consider.
 * @param rank ID of the rank that calls the function.
 * 
 * @return Returns an integer representing the index of the subtree given to the rank.
 */

int get_sub_tree_index(int num_thread, int rank){
    /* If we have more than one thread than the rank 0 must jump the first num_thread-1
       while the other ranks must add their rank id to the count
    */
    if(num_thread>1)    
        return num_thread-1+rank; // we need to get an index of an array so we subtract 1 from the count
    // Num_threads is equal to 1 so we only have rank 0 and its subtree is at index 0
    return rank;
}


int main(int argc, char **argv){    
    
    if(argc < 5){
        fprintf(stderr,"Usage:/n%s <numero thread omp> <data to find> <data file> <optmization>/n",argv[0]);
        exit(EXIT_FAILURE);
    }
    if(atoi(argv[1])<=0){
        fprintf(stderr,"Number of threads must be greater than zero/n");
        exit(EXIT_FAILURE);
    }
    int rank, num_rank;    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &num_rank);

    int thread = atoi(argv[1]);
    Data *dataToFind = createData(argv[2],0);
    
    struct timespec start,end, total_start, total_end;
    long n;
    double total_time, seconds, creation_time, comunication_time=0, search_time, linearization_time;
    AvlNode *array_node;
    int size;

    /* Start MPI Data definition */
    int nBlocks = 2;        
    int array_pf_blocklen[2] = {1, 1};
    #ifdef FLOAT_KEY
        MPI_Datatype array_of_type [2] = {MPI_FLOAT, MPI_INT};        
    #else
        MPI_Datatype array_of_type [2] = {MPI_INT, MPI_INT};        
    #endif
    MPI_Aint array_of_displacement[2];
    
    MPI_Get_address(&(((Data*)0)->key), &array_of_displacement[0]);
    MPI_Get_address(&(((Data*)0)->value), &array_of_displacement[1]);
    MPI_Aint base = array_of_displacement[0];
    array_of_displacement[0] -= base;
    array_of_displacement[1] -= base;    
    MPI_Datatype MPI_MyData;
    MPI_Type_create_struct(nBlocks, array_pf_blocklen, array_of_displacement,array_of_type,&MPI_MyData);
    MPI_Type_commit(&MPI_MyData);
    /* End MPI Data definition */

    /* Start MPI AvlNode definition*/
    int nBlocks2 = 4;
    int array_pf_blocklen2[4] = {1,1, 1, sizeof(int*)+3*sizeof(AvlNode*)};
    MPI_Datatype array_of_type2 [4] = {MPI_INT, MPI_INT, MPI_MyData, MPI_BYTE};
    MPI_Aint array_of_displacement2[4];

    MPI_Get_address(&(((AvlNode*)0)->height), &array_of_displacement2[0]);
    MPI_Get_address(&(((AvlNode*)0)->valid), &array_of_displacement2[1]);
    MPI_Get_address(&(((AvlNode*)0)->data), &array_of_displacement2[2]);
    MPI_Get_address(&(((AvlNode*)0)->node_count), &array_of_displacement2[3]);    
    
    
    MPI_Aint base2 = array_of_displacement2[0];
    array_of_displacement2[0] -= base2;
    array_of_displacement2[1] -= base2;
    array_of_displacement2[2] -= base2;
    array_of_displacement2[3] -= base2;    
    MPI_Datatype MPI_AVLNODE;
    MPI_Type_create_struct(nBlocks2, array_pf_blocklen2, array_of_displacement2,array_of_type2,&MPI_AVLNODE);
    MPI_Type_commit(&MPI_AVLNODE);
    /* End AvlNode definition*/


    // Start the timer to get the program's duration
    clock_gettime(CLOCK_MONOTONIC, &total_start);
    AvlTree *tree;
    if(rank == 0){        
        clock_gettime(CLOCK_MONOTONIC, &start);
        tree = loadTreeFromFile(argv[3],LOG_FILE);            
        clock_gettime(CLOCK_MONOTONIC, &end);        
        creation_time = compute_time(start,end);
        size = (1 << (*tree)->height) -1;  // Maximum number of elements that a tree of height h can have (2^h)-1
        array_node = (AvlNode*) malloc(sizeof(AvlNode)*size);                        
        clock_gettime(CLOCK_MONOTONIC, &start);
        array_node = parallal_heaps_creation(tree,thread);                 
        clock_gettime(CLOCK_MONOTONIC, &end);
        linearization_time = compute_time(start,end);
    }
            
    MPI_Bcast(&size, 1, MPI_INT, 0, MPI_COMM_WORLD);


    if(rank != 0){
        array_node = (AvlNode *) malloc(sizeof(AvlNode)*size);
    }    
    
    /* we need a barrier to measure the communication time in the correct way, otherwise if the rank0
     * execute che MPI_Bcast and the other rank don't execute it because they haven't completed the operation
     * before yet than we count the waiting time too.
    */
    MPI_Barrier(MPI_COMM_WORLD);
    clock_gettime(CLOCK_MONOTONIC, &start);     
    MPI_Bcast(array_node,size, MPI_AVLNODE,0, MPI_COMM_WORLD);    
    clock_gettime(CLOCK_MONOTONIC, &end);
    comunication_time +=  compute_time(start,end);          

    /* ------------------------------------- Search logic ------------------------------------- */

    int found_node_index = -1; // Index of the find node, -1 if not found
    int index_to_jump = get_sub_tree_index(num_rank, rank);   // Index of the sub tree assigned to this rank
    
    // The rank 0 check all the nodes that aren't in any of the sub trees
    if(rank == 0){
        clock_gettime(CLOCK_MONOTONIC, &start);     
        #pragma omp parallel for
        for (int i=0;i<index_to_jump;i++){   // The number of nodes that aren't assignet to any subtree are num_thread-1         
            if(dataEqual(&array_node[i].data,dataToFind))
                found_node_index = i;
            invalidateNode(&array_node[i]);
        }
        clock_gettime(CLOCK_MONOTONIC, &end);
        search_time += compute_time(start,end);;            
    }

    
    /* Get the index of the smallest element in the subtree with the root at index_to_jump */
    int min_node_index = index_to_jump;    
    /* To get the smallest element i need to get the leftmost element of the sub tree. So i need to go h-1 times
       to the left.        
    */
    for(int i=0;i<array_node[index_to_jump].height-1;i++)
        min_node_index=  (2*min_node_index +1);    
    
    int node_at_h = (1<<(array_node[index_to_jump].height-1));
    int offset;
    // If we have only one thread than the offset can be 1
    (thread<2)? (offset = 1): (offset = node_at_h/(thread-1));
    int local_index = -1;
    /* Each rank start a thread to permform the binary search*/    
    #pragma omp parallel shared(found_node_index, min_node_index,offset,index_to_jump) private(start,end,local_index) num_threads(thread)
    {
        
        int id = omp_get_thread_num();
        local_index=-1;  
        double s_time=0;
        // The thread 0 perform the normal binary search and we get its time
        if(id == 0){       
            clock_gettime(CLOCK_MONOTONIC, &start);
            local_index = binary_heap_search(array_node,index_to_jump,size,dataToFind);
            clock_gettime(CLOCK_MONOTONIC, &end);         
            #pragma omp critical          
            {       
                search_time = compute_time(start,end); // We set the search time to be be that of thread 0            
            }
            
        }else{                        
            // The other thread start the search from a leaf and stop when we found the node or when 
            int i = min_node_index + ((id-1)*(offset));
            if(array_node[i].node_count==NULL){                
                i = (int)((i-1)/2);                
            }
            clock_gettime(CLOCK_MONOTONIC, &start);                                        
            local_index = reverse_heap_search(array_node, i, dataToFind);                        
            clock_gettime(CLOCK_MONOTONIC, &end);    
            s_time =  compute_time(start,end);
        }
        

        if(local_index != -1){
            /* 
             *  If one of the threads found the node than we update the shared variable found_node_index
             *  and set the search time compute by the thread.
             *  This section can be a critical section for threads but we don't need to worry about the 
             *  concurrent access to the shared variable because if the data is in the tree it is unique.
            */
            found_node_index = local_index;             
            #pragma omp critical
            {
                if(search_time <s_time)
                    search_time = s_time;
            }
        }
    }    
    
    int global_found_index = -1;
    MPI_Reduce(&found_node_index, &global_found_index, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);


    double final_search_time = 0; // Max search time beetwee all ranks if the node is not found, min otherwise
    if(global_found_index!=-1)
        MPI_Reduce(&search_time, &final_search_time, 1, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);
    else
        MPI_Reduce(&search_time, &final_search_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    clock_gettime(CLOCK_MONOTONIC, &total_end);
    total_time = compute_time(total_start,total_end);



    if(rank==0){
        /* Definition of the output file based on the optimization used and the tree size */
        char *msg = (char *) malloc(sizeof(char)*200);
        if(global_found_index!=-1){            
            sprintf(msg,"[+] Found node %s",get_data_info(&array_node[global_found_index].data));
            write_to_log(msg);            
        }
        else{
            sprintf(msg,"[+] Node not found");
            write_to_log(msg);
        }
            
        free(msg);

        char *output_file = (char *)malloc(sizeof(char)*500);            
        #ifdef FLOAT_KEY
            sprintf(output_file,"./Result/RawData/opt%s/float/size_%d.csv",argv[4],*(*tree)->node_count);
        #else
            sprintf(output_file,"./Result/RawData/opt%s/int/size_%d.csv",argv[4],*(*tree)->node_count);
        #endif
        /* Genereation of the string to write in the result file */
        char *result = (char *) malloc(sizeof(char)*500);
        sprintf(result,"MPI_OMP;%d;%d;0;%0.9f;%0.9f;%0.9f;%0.9f;%0.9f\n", num_rank, thread, total_time, creation_time, final_search_time, comunication_time, linearization_time);
        FILE *f = fopen(output_file,"a");
        if(f == NULL){
            exit(EXIT_FAILURE);
        }
        fprintf(f,"%s",result);
        fclose(f);
        free(output_file);
        free(result);
        destroyAvlTree(tree);
    }

    

    free(array_node);
    free(dataToFind);    
    
    MPI_Finalize();

    return 0;
}