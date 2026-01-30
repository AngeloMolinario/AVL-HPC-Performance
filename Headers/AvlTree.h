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
 * This file is the AvlTree file header to define the structure of a Tree and its base functions
 *

 */

#ifndef AVL_TREE
#define AVL_TREE

#include "TNode.h"
#include "TData.h"

/**
 * @brief AvlTree type definition
*/
typedef AvlNode* AvlTree;


/*  
 * Functions signature defintion
 * (P.S. - The functions that handle the remove of a node isn't implemented because we don't need it )
 * 
 */
AvlTree* createAvlTree();
AvlTree * loadTreeFromFile(const char *filename, const char *log_filename);
AvlNode* insertNode(AvlTree *, Data *);
AvlNode* searchData(AvlTree *, Data *);
AvlNode* findMin(AvlTree *);
AvlNode* findMax(AvlTree *);
AvlNode* recomputeHeight(AvlNode *);
int left_height(AvlNode *);
int right_height(AvlNode *);
bool isBalanced(AvlNode *);
void destroyAvlTree(AvlTree *);
void visitInOrder(AvlTree );
void visitPreOrder(AvlTree );
void visitPostOrder(AvlTree );
void printNodeInfo(AvlNode *);

#endif