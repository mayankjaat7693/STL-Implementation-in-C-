#ifndef _LIST_ITERATOR_
#define _LIST_ITERATOR_
#include<mylist.h>
#include<list_node.h>
#include<list_iterator.h>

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
