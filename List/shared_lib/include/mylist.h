#ifndef __MYLIST__
#define __MYLIST__
#include<iostream>
#include<cstdint>
#include<list_node.h>
#include<list_iterator.h>
using namespace std;
class list_iterator;
class list_node;
class list
{
private :

int faltu;
size_t count;
list_node *head;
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

friend class list_node;
friend class list_iterator;
};

#endif
