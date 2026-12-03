#ifndef __MYFORWARDLIST__
#define __MYFORWARDLIST__
#include<iostream>
#include<cstdint>
using namespace std;
class list
{
private :
class list_node
{
private :
int *element;
list_node *pre;
list_node *next;
public:
list_node();
list_node(int element);
friend class list_iterator;
friend class list;
};

class list_iterator
{
private :
list_node *_list;
size_t index;
public :
// Constructors
list_iterator(list_node *_list,size_t index);

// Access operators
int& operator*();
int& operator->();

// Increament/Decreament operators
void operator++();
void operator++(int);
// Compare Operators
bool operator==(const list_iterator&other) const;
bool operator!=(const list_iterator&other) const;
friend class list;
};
int faltu;
size_t count;
list_node *head;
list_node *bottom;
public :
// Constructors 
list();
list(size_t count,const int&value);
list(const list&other);
list(list&&other);
list(initializer_list<int>ilist);

// Destructor
~list();

//Assignment Operators
list& operator=(const list&other);
list& operator=(list&&other);
list& operator=(initializer_list<int>ilist);

// Element Access
int& front();
int& back();
int& at(size_t pos);

// Iterators
list_iterator begin();
list_iterator end();

// Capacity
bool empty();
size_t size();
size_t max_size();

// Modifiers
void clear();
void insert(size_t pos,int element);
void insert(size_t pos,size_t count,int element);
void insert(size_t pos,initializer_list<int>ilist);
void erase(size_t pos);
void push_front(int element);
void pop_front();
void push_back(int element);
void pop_back();
void resize(size_t count);
void resize(size_t count,int element);
};
#endif

