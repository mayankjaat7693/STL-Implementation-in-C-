#ifndef __MYSET__
#define __MYSET__
#include<iostream>
#include<cstdint>
#include<stack>
#include<queue>
#include<set_iterator.h>
#include<set_node.h>
using namespace std;
class avl_set_node;
class avl_set_iterator;
class avl_set
{
private :
// private member of avl_set
avl_set_node *root;
int node_count;
int get_height(avl_set_node *t);
void copy_tree(avl_set_node *root);
void balance_it(stack<avl_set_node *>&stk);
void _clear(avl_set_node *t);
public:
// Constructor of avl_set class
avl_set();
avl_set(const avl_set&other);
avl_set(avl_set&&other);
avl_set(initializer_list<int>list);

// Destructor 
~avl_set();

// Assignment Operators
avl_set& operator=(const avl_set&other);
avl_set& operator=(avl_set&&other);
avl_set& operator=(initializer_list<int>list);

// Capacity
bool empty();
int size();

// Modifiers 
void insert(int element);
void erase(int element);
void clear();

// Lookup 
bool find(int element);
int count(int element);
bool contains(int element);
 
// Iterators 
avl_set_iterator begin();
avl_set_iterator end();
void level_order_traversal();
};
#endif
