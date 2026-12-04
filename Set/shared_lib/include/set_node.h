#ifndef _AVL_SET_NODE_
#define _AVL_SET_NODE_
#include<iostream>
#include<myset.h>
#include<set_iterator.h>

class avl_set;
class avl_set_iterator;

class avl_set_node
{
private :
int element;
avl_set_node *left;
avl_set_node *right;
public:
// Constructor of avl_set_node 
avl_set_node(int element);          
friend class avl_set_iterator;
friend class avl_set;
};
#endif
