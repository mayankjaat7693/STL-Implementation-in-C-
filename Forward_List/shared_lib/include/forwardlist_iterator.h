#ifndef _FORWARDLIST_ITERATOR_
#define _FORWARDLIST_ITERATOR_
#include<myforwardlist.h>
#include<forwardlist_node.h>
class list;
class list_node;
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
#endif
