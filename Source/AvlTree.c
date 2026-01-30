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
 * This file contain the implementation of the AvlTree header file  
 * 
 */


#include <stdio.h>
#include <stdlib.h>
#include "../Headers/TNode.h"
#include "../Headers/AvlTree.h"
#include "../Headers/TData.h"



/* Utility function declaration */
AvlNode * addLeft(AvlNode *, Data *);
AvlNode * addRight(AvlNode *, Data *);
AvlNode * tallestChild(AvlNode *, bool);
AvlNode * tallestGrandchild(AvlNode *);
AvlNode * restructure(AvlTree *, AvlNode *);
void rebalance(AvlTree *, AvlNode *);
void rotate(AvlTree *, AvlNode *);
void _relink(AvlNode *, AvlNode *, bool );
int leftNodeCount(AvlNode *);
int rightNodeCount(AvlNode *);

/**
 * @brief Function that create a Tree structure. If the Tree allocation fails return NULL
 * 
 * @return Pointer to the new allocated tree, NULL on failure
 * 
*/
AvlTree * createAvlTree(){
    AvlTree *tree = (AvlTree *) malloc(sizeof(AvlTree));
    if( tree == NULL){
        return NULL;
    }
    //We have allocated the tree space but we don't have a node yet so we set it to NULL
    *tree = NULL;
    return tree;
}

/**
 * @brief Function that deallocates all the space allocated for the tree and its nodes.
 * 
 * @return Pointer to the tree to deallocate
 * 
*/
void destroyAvlTree(AvlTree *tree){
    if(*tree==NULL){
        return;
    }    
    destroyAvlTree(&(*tree)->left);
    destroyAvlTree(&(*tree)->right);    
    destroyNode(*tree);    
}


/**
 * @brief Function that given a data and a tree, create a new node and insert it into the tree.
 * If the tree is empty the function create the new node and sets it as the root. If the tree alreay
 * has a root than the function use the result of the search to obtain the position at which to
 * insert the new node. If the search function finds the Node than we update its data with the new node data
 * otherwise we add the new node as a leaf and call the rebalance function that check if the tree is balanced 
 * and otherwise rebalace it.
 * 
 * @param tree Pointer to the tree structure where the new node will be inserted
 * @param data Pointer to the data to be inserted into the tree
 * 
 * @return Pointer to the inserted node.
 * 
*/
AvlNode * insertNode(AvlTree *tree, Data *data){
    // Se l'albero è vuoto allora devo inserire la root
    if(*tree == NULL){
        *tree = createNode(data);
        //*tree = recomputeHeight(*tree);          
        return *tree;
    }        
    // Eseguo la ricerca per vedere se il nodo è già presente
    AvlNode *node = searchData(tree,data);
    AvlNode *addedNode =NULL;
    if(dataEqual(&node->data,data)){
        // Se la chiave è già presente all'interno dell'albero allora trovo il nodo associato alla chiave
        // e aggiorno il suo valore e restituisco il nodo aggiornato
        updateNode(node, data);
        return node;
    }
    if(dataGreater(data,&node->data)){
        // Inserisco nuovo nodo come figlio destro        
        addedNode = addRight(node,data);         
    }else if (dataLess(data,&node->data)){
        // Inserisco nuovo nodo come figlio sinistro
        addedNode = addLeft(node,data);
    }    
    rebalance(tree,addedNode);       
    return addedNode;
}

/**
 * @brief Function that create an avl tree from a file containing the list of data. The data in the file 
 * must be formatted according to the following rules:
 *  
 *      key1 value1
 *      key2 value2
 *      ....
 *      keyN valueN
 * 
 * where value is an integer value while key is a string value that will be converted to the appropriate
 * type from the function createData().
 * 
 * 
 * @param filename String containing the path of the file containing the data to be inserted into the tree
 * @param log_filename String containing the path of the log file
 * 
 * @return Pointer to the create tree, NULL on failure.
 * 
*/
AvlTree * loadTreeFromFile(const char *filename, const char *log_filename){
    FILE *log_file = fopen(log_filename,"a");
    if (log_file == NULL){
        fprintf(stderr,"Impossibile aprire il file di log %s\n",log_filename);
        exit(EXIT_FAILURE);
    }
    AvlTree *tree = createAvlTree();
    if(tree==NULL){
        fprintf(log_file,"[-] Failed to create a tree");
        exit(EXIT_FAILURE);
    }
    FILE *file = fopen(filename,"r");
    
    
    if (file == NULL) {
        fprintf(log_file, "[-] Impossibile aprire il file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    char *chiave=(char*)malloc(sizeof(char)*500);
    int value = 0;  
    int t;
    while(!feof(file)){                
        t=fscanf(file, "%s",chiave);
        if(chiave[0] == '\0') // empty line
            continue;
        t=fscanf(file, " %d",&value);
        AvlNode *node = insertNode(tree, createData(chiave,value));
        
        if(node == NULL){
            fprintf(log_file, "[-] Inserimento del nodo (%s,%d) non riuscito\n",chiave,value);
        }        
    }    
    fclose(file);
    fclose(log_file);    
    free(chiave);
    return tree;
}

/**
 * @brief Function that search for a specific data in a tree. If the data is found that a pointer to that 
 * node is returned, if the node is not found then the function returns the last node visited which is certainly
 * a lead.
 * 
 * @param tree Pointer to the tree
 * @param data Pointer to the data to be searched 
 * 
 * @return Pointer to the found node, or the last visited node if the data waw not found
 * 
*/
AvlNode * searchData(AvlTree *tree, Data *data){
    AvlNode *current, *prev;
    current = *tree;
    prev = NULL;
    while(current != NULL){
        if(dataEqual(&current->data, data)){
            return current;
        }else if (dataGreater(data, &current->data)){
            prev = current;
            current = current->right;
        }else{
            prev = current;
            current = current->left;
        }
    }
    return prev;
}

/**
 * @brief Function that check if a specific node is balanced.
 *  
 * @param node The node to check 
 * 
 * @return Return true if the node is balanced, false otherwise
 * 
*/
bool isBalanced(AvlNode *node){    
    int l,r;
    l = left_height(node);
    r = right_height(node);    
    return abs(l-r) <= 1;
}

/**
 * @brief Function that recompute the heigh of a node.
 *  
 * @param node Pointer to the node to recompute 
 * 
 * @return Pointer to the modified node
 * 
*/
AvlNode * recomputeHeight(AvlNode *node){    
    int lf = left_height(node);
    int rg = right_height(node);
    int max = (lf>=rg) ? lf: rg;
    node->height = 1+max;    
    return node;    
}

/**
 * @brief Function that return the heigh of the left child of the node if exists.
 *  
 * @param node Pointer to the node to consider 
 * 
 * @return Height of the left child of node if exists, 0 otherwise
 * 
*/
int left_height(AvlNode *node){
    if(node->left == NULL) return 0;
    return node->left->height;    
}

/**
 * @brief Function that return the heigh of the right child of the node if exists.
 *  
 * @param node Pointer to the node to consider 
 * 
 * @return Height of the right child of node if exists, 0 otherwise
 * 
*/
int right_height(AvlNode *node){        
    if(node->right == NULL) return 0;
    return node->right->height;
}


/**
 * @brief Function that return the min node of a tree.
 *  
 * @param node Pointer to the tree
 * 
 * @return Pointer to the min node of the tree, NULL if the tree is empty
 * 
*/
AvlNode* findMin(AvlTree *tree){
    if(*tree == NULL) return NULL;
    AvlNode *temp = *tree;
    while(temp->left != NULL)
        temp = temp->left;
    return temp;
}

/**
 * @brief Function that return the max node of a tree.
 *  
 * @param node Pointer to the tree
 * 
 * @return Pointer to the max node of the tree, NULL if the tree is empty
 * 
*/
AvlNode* findMax(AvlTree *tree){
    if(*tree == NULL) return NULL;
    AvlNode *temp = *tree;
    while(temp->right != NULL)
        temp = temp->right;
    return temp;
}

/**
 * @brief Function that print all the nodes in the tree from the min to the max
 *  
 * @param tree Pointer to the tree to print  
 * 
*/
void visitInOrder(AvlTree tree){
    if(tree != NULL){        
        visitInOrder(tree->left);
        printNodeInfo(tree);        
        visitInOrder(tree->right);
    }
}

/**
 * @brief Function that visit all the nodes in the tree printing the root node, the left child and
 * than the right child.
 *  
 * @param tree Pointer to the tree to print  
 * 
*/
void visitPreOrder(AvlTree tree){
    if(tree != NULL){ 
        printNode(tree);                
        visitPreOrder(tree->left);        
        visitPreOrder(tree->right);
    }
}

/**
 * @brief Function that print all the nodes in the tree from the max to the min
 *  
 * @param tree Pointer to the tree to print  
 * 
*/
void visitPostOrder(AvlTree tree){
    if(tree != NULL){        
        visitPostOrder(tree->left);        
        visitPostOrder(tree->right);
        printNode(tree);        
    }
}

/**
 * @brief Function that given a node print all its data.
 *  
 * @param tree Pointer to the node 
 * 
*/
void printNodeInfo(AvlNode *node){
    printf("\n************************************\n");
    printf("Node Data -> ");
    printData(&node->data);
    printf("/nNode height -> %d",node->height);
    printf("/nNode count -> %d",*node->node_count);
    printf("/nParent node -> ");
    printNode(node->parent);
    printf("/nLeft child -> ");
    printNode(node->left);
    printf("/nRight child -> ");
    printNode(node->right);
    printf("\n************************************\n");
}

/**
 * @brief Function that given a lead node, create a new node with data and
 * add it as a left child
 *  
 * @param node Leaf node 
 * @param data Data to add 
 * 
 * @return the new node added, NULL on failure
*/

AvlNode * addLeft(AvlNode *node, Data *data){
    if(node == NULL) return NULL;
    AvlNode *new = createNode(data);
    node->left = new;
    new->parent = node;
    return new;
}   

/**
 * @brief Function that given a lead node, create a new node with data and
 * add it as a right child
 *  
 * @param node Leaf node 
 * @param data Data to add 
 * 
 * @return the new node added, NULL on failure
*/
AvlNode * addRight(AvlNode *node, Data *data){
    if(node == NULL) return NULL;
    AvlNode *new = createNode(data);
    node->right = new;
    new->parent = node;
    return new;
}

/**
 * @brief Function that given a node return its tallest child.
 *  
 * @param node Pointer to the node 
 * @param favorLeft If true, choose the left child when the left height and the right are equal.
 * 
 * @return the pointer to the tallest child of node
 * 
*/
AvlNode * tallestChild(AvlNode * node, bool favorLeft){       
    int left, right;
    left = left_height(node);
    right = right_height(node);
    if((left == right) && favorLeft) return node->left;
    return (left>right) ? node->left : node->right;
}

/**
 * @brief Function that given a node return its tallest grand child. The function get first the tallest child
 * and than use the found node to get the tallest grand child. Il the middle node found is a left child than
 * we favour the left grand child otherwise we favor the rifht grand child.
 *  
 * @param node Pointer to the node 
 * 
 * @return the pointer to the tallest grandchild of node.
 * 
*/
AvlNode * tallestGrandchild(AvlNode *node){
    AvlNode * child = tallestChild(node, true);     
    // Se è un figlio sx, favorisco il nipote sx altrimenti il dx        
    child = tallestChild(child, (node->left == child));    
    return child;
}

/**
 * @brief Function that given a parent node and a child set the link between them.
 *  
 * @param parent Pointer to the parent node
 * @param child Pointer to the child node
 * @param make_left_child If true, we the set child as the left child of parent, as right otherwise
 *  
 * 
*/
void _relink(AvlNode *parent, AvlNode *child, bool make_left_child){
    if(make_left_child)
        parent->left = child;
    else    
        parent->right = child;
    if (child != NULL){
        child->parent = parent;
    }
}

/**
 * @brief Function that given a root node and a node. Performs a rotation on the node.
 *  
 * @param root Pointer to the root node 
 * @param x Pointer to the node to rotate
 *  
 * 
*/
void rotate(AvlTree *root, AvlNode *x){    
    AvlNode *y = x->parent; 
    AvlNode *z = y->parent;                
    if(z==NULL){
        *root = x;        
        x->parent = NULL;               
    }
    else{
        _relink(z,x, y==z->left);
    }          

    *x->node_count = *y->node_count;
    if(x == y->left){
        /*
         * Case 1: x is the left child of y
         *         y                       x
         *       /   \                   /    \
         *      x    T3    ---->        T1     y  
         *     / \                            / \
         *   T1  T2                         T2  T3 
        */
       // Update the node count of the modified node
        *y->node_count = rightNodeCount(y) + rightNodeCount(x) + 1;                  
        
        // update the link between the node         
        _relink(y,x->right, true);
        _relink(x,y,false);               
        
        
    }else {
        /*
         * Case 2: x is the right child of y
         *         y                       x
         *      /    \                   /   \
         *     T1     x  ---->          y    T3
         *           / \               / \
         *         T2  T3            T1  T2 
        */        
        // update the node count of the node
        *y->node_count = leftNodeCount(y) + leftNodeCount(x) + 1;                    
        _relink(y,x->left,false);                 
        _relink(x,y,true);                                
    }        
}

/**
 * @brief Function that given a tree and a node, perform a tree restructure to balance the node.  
 *  
 * @param tree Pointer to the tree that contains x
 * @param x Pointer to the node to restructure
 * 
 * @return the pointer to the tallest child of node
 * 
*/
AvlNode * restructure(AvlTree *tree, AvlNode *x){
    AvlNode *y,*z;
    y = x->parent;
    z = y->parent;
    /* If the node are aligned than we perform a single rotation
     *  z                                   z
     *   \                  x              /
     *    y        -->     / \    <---    y
     *     \              x   y          /
     *      x                           x
     * 
     * If the node aren't aligned than we perform a double rotation
     * 
     *   z                                   z
     *    \                 x               /
     *     y     -->       / \   <---      y
     *    /               z   y             \
     *   x                                   x
    */
    if(((x==y->right)&&(y==z->right)) || ((x==y->left)&&(y==z->left))){
        rotate(tree,y);
        return y;
    }else{
        rotate(tree,x);
        rotate(tree,x);
        return x;
    }
}

/**
 * @brief Function that given an inserted node and its tree check if the tree is left balanced after
 * the insertion, if not perform the resctructure operation to make the tree balanced. In both cases the 
 * function update the node count of all nodes from the added node to the root, that make the insertion
 * operation alway O(log n) 
 *  
 * @param tree Pointer to the tree that contains node
 * @param node Pointer to the node that added node
 * 
 * 
*/
void rebalance(AvlTree *tree, AvlNode *node){    
    AvlNode *tmp = node;
    while(node != NULL){        
        if(!isBalanced(node)){                    
            AvlNode *tmp = tallestGrandchild(node);                       
            node = restructure(tree,tmp); 
            node->left = recomputeHeight(node->left);            
            node->right = recomputeHeight(node->right); 
            tmp = node;           
        }
        node = recomputeHeight(node);  
        *node->node_count = leftNodeCount(node) + rightNodeCount(node) + 1;                                
        node = node->parent;        
    }
}

/**
 * @brief Function that given a node return the number of node that the subtree rooted in its
 * left child has.
 *  
 * @param node Pointer to the tree that contains x 
 * 
 * @return the number of node that the subtree rooted in its left child, 0 if the left child is null
 * 
*/
int leftNodeCount(AvlNode *node){
    return (node->left==NULL) ? 0 : *node->left->node_count;
}

/**
 * @brief Function that given a node return the number of node that the subtree rooted in its
 * right child has.
 *  
 * @param node Pointer to the tree that contains x 
 * 
 * @return the number of node that the subtree rooted in its right child, 0 if the right child is null
 * 
*/
int rightNodeCount(AvlNode *node){
    return (node->right==NULL) ? 0 : *node->right->node_count;
}
