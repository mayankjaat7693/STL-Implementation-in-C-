#ifndef __MYMAP__
#define __MYMAP__
#include<iostream>
#include<stack>
#include<queue>
using namespace std;

class rb_map
{
class rb_map_node 
{
private  :
pair<int,string>pr;
char color;
rb_map_node *left;
rb_map_node *right;
public :
rb_map_node(pair<int,string>pr);
friend class rb_map_iterator;
friend class rb_map;
};
rb_map_node *root;
int node_count;
copy_tree(rb_map_node *root);
void balance_it(stack<rb_map_node*>&stk);
void _clear(rb_map_node *root);



class rb_map_iterator
{
private :
stack<rb_map_node *>stk;
public :
// Increament Operators 
void operator++();            // Prefix Increament
void operator++(int);         // Postfix Increament

// Access Operators 
int& operator*();
int operator->();

// Compare Operator
bool operator==(const rb_map_iterator&other)const;
bool operator!=(const rb_map_iterator&other)const;
};

// Constructor 
rb_map();                          // Defualt constructor
rb_map(const rb_map&other);        // Copy constructor
rb_map(rb_map&&other);             // Move constructor
rb_map(initializer_list<value_type>list);

// Destructor
~rb_map();

// Assignment Operators
rb_map& operator=(const rb_map&other);
rb_map& operator=(rb_map&&other);

// Element Access 
string at(const int&key);         // access element with key
string operator[](const int&key); // access or insert key 
string operator[](int &&key);     // Move-key overload

// iterator
rb_map_iterator begin();
rb_map_iterator end();

// capacity
bool empty();
int size();
int max_size();

// Modifiers
void insert(pair<int,string>pr);
void erase(int key);
void clear();
void swap();

// Lookup Operations
rb_map_iterator find(int key);
int count(int key);
bool contains(int key);
};

