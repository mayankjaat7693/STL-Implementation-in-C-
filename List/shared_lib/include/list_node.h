#ifndef _LIST_NODE_
#define _LIST_NODE_
#include<iostream>
#include<mylist.h>
#include<list_iterator.h>
class list;
class list_iterator;

class list_node
{
private :
int *element;
list_node *next;
public:
list_node();
list_node(int element);
friend class list;
friend class list_iterator;
};
#endif
