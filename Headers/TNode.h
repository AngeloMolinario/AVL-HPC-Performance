/*
 * Course: High Performance Computing 2022/2023
 *
 * Lecturer: Francesco Moscato	fmoscato@unisa.it
 *
 * Student: Molinario Angelo <matricola> a.molinario3@studenti.unisa.it
 *
 *
 * This file is the TNode file header to define the structure of a node and its base functions
 *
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
 */

#ifndef TREE_NODE
#define TREE_NODE

#include <stdbool.h>
#include "TData.h"


/**
 * @brief Definition of the TNode struct used in the tree structure.
*/
struct TNode{
    int height; // height of the node
    int valid; // Used to check if the node il already visited by another thread
    Data data; // Data contained in the node
    int *node_count; // Numbers of nodes of the subtree with this node as a root
    struct TNode * left; // Left child of the node
    struct TNode *right; // Right child of the node
    struct TNode *parent; // Parent node
};

/**
 * @brief Definition of the AvlNode type.
*/
typedef struct TNode AvlNode;

/* Function signature definition */
AvlNode *createNode(Data *dato);
void destroyNode(AvlNode *node);
void printNode(AvlNode *node);
void updateNode(AvlNode *node, Data *data);
void invalidateNode(AvlNode *node);
bool nodeEqual(AvlNode *node1, AvlNode *node2);
bool nodeGreater(AvlNode *node1, AvlNode *node2);
bool nodeLess(AvlNode *node1, AvlNode *node2);
int isNodeValid(AvlNode *node);


#endif