#ifndef _AVL_SET_ITERATOR_
#define _AVL_SET_ITERATOR_
#include<iostream>
#include<myset.h>
#include<set_node.h>
using namespace std;
class avl_set;
class avl_set_node;

class avl_set_iterator
{
private :
stack<avl_set_node *>stk;
public :
// Access operator
int& operator*();
int operator->();

// Increament operator
void operator++();
void operator++(int);

// Compare operator
bool operator==(const avl_set_iterator&other)const;
bool operator!=(const avl_set_iterator&other)const;
friend class avl_set_node;
friend class avl_set;
};
#endif
