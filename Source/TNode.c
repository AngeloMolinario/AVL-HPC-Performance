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
 * This file contain the implementation of the TNode header file 
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include "../Headers/TNode.h"


/**
 * @brief Function for creating a new node.
 * 
 * @param dato Pointer to the data that will be stored in the node
 * 
 * @return Pointer to the created node
 * 
*/
AvlNode *createNode(Data *dato){
    AvlNode *node = (AvlNode *)malloc(sizeof(AvlNode));
    node->node_count = calloc(sizeof(int), 1);
    *node->node_count= 1;
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;
    node->height = 0;
    node->data = *dato;
    node->valid = 1;    
    return node;
}

/**
 * @brief Function for destroy a node.
 * 
 * @param node Pointer to the node to be destroyed  
 * 
*/
void destroyNode(AvlNode *node){
    free(node->node_count);
    free(node);    
}

/**
 * @brief Function to print the data of a node
 * 
 * @param node Pointer to the data that will be printed
 * 
*/
void printNode(AvlNode *node){
    if(node == NULL)
        printf("NULL");
    else {
        (node->valid) ? printf("Valid ") : printf("Not valid ") ;
        printData(&node->data);
    }
    
        
    printf(" ");
}

/**
 * @brief Function that given a node uptdate its data to the given data
 * 
 * @param node Pointer to the node that will be updated
 * @param data Pointer to the new data
 * 
*/
void updateNode(AvlNode *node, Data *data){
    if((node==NULL)||(data==NULL))
        return;
    updateValue(&(node->data),data->value);
}

/**
 * @brief Function that given a node set its valid state to false
 * 
 * @param node Pointer to the node to invalidate
 *  
*/
void invalidateNode(AvlNode *node){
    if(node!=NULL)
        node->valid = 0;
}

/**
 * @brief Function that given two nodes returns if they are equal
 * 
 * @param node1 Pointer to the first node to compare
 * @param node2 Pointer to the second node to compare
 * 
 * @return false if one of the nodes is null or if the data in the nodes are different, true otherwise
 *   
*/
bool nodeEqual(AvlNode *node1, AvlNode *node2){
    if((node1==NULL)||(node2==NULL))
        return false;
    return dataEqual(&node1->data, &node2->data);
}

/**
 * @brief Function that given two nodes return true if the first node is greater than the second
 * 
 * @param node1 Pointer to the first node to compare
 * @param node2 Pointer to the second node to compare
 * 
 * @return false if one of the nodes is null or if the data of the first node is lesser than
 * the socond node's data, true otherwise
 *   
*/
bool nodeGreater(AvlNode *node1, AvlNode *node2){
    if((node1==NULL)||(node2==NULL))
        return false;
    return dataGreater(&node1->data, &node2->data);
}

/**
 * @brief Function that given two nodes return true if the first node is lesser than the second
 * 
 * @param node1 Pointer to the first node to compare
 * @param node2 Pointer to the second node to compare
 * 
 * @return false if one of the nodes is null or if the data of the first node is greater than
 * the second node's data, true otherwise
 *   
*/
bool nodeLess(AvlNode *node1, AvlNode *node2){
    if((node1==NULL)||(node2==NULL))
        return false;
    return dataLess(&node1->data, &node2->data);
}

/**
 * @brief Function that given a node return its validity
 * 
 * @param node Pointer to the node to check
 * 
 * @return 1 if the node is valid, 0 otherwise
 *   
*/
int isNodeValid(AvlNode *node){
    return node->valid!=0;
}