#ifndef __MYSET__
#define __MYSET__
#include<iostream>
#include<cstdint>
#include<stack>
#include<queue>
using namespace std;
class avl_set
{
private :
class avl_set_node
{
private :
int element;
avl_set_node *left;
avl_set_node *right;
public:
// Constructor of avl_set_node 
avl_set_node(int element);          
friend class iterator_avl_set;
friend class avl_set;
};
// private member of avl_set
avl_set_node *root;
size_t node_count;
size_t get_height(avl_set_node *t);
void copy_tree(avl_set_node *root);
void balance_it(stack<avl_set_node *>&stk);
void _clear(avl_set_node *t);
public:
class iterator_avl_set
{
private :
stack<avl_set_node *>stk;
public :
// Constructor of iterator 
iterator_avl_set();

// Access operator
int& operator*();
int operator->();

// Increament operator
void operator++();
iterator_avl_set operator++(int);

// Compare operator
bool operator==(const iterator_avl_set&other)const;
bool operator!=(const iterator_avl_set&other)const;
friend class avl_set_node;
friend class avl_set;
};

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
size_t size();

// Modifiers 
void insert(int element);
void erase(int element);
void clear();

// Lookup 
bool find(int element);
int count(int element);
bool contains(int element);
 
// Iterators 
iterator_avl_set begin();
iterator_avl_set end();
void level_order_traversal();
};
#endif
