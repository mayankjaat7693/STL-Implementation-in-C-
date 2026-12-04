#ifndef __FORWARDLIST_NODE_
#define __FORWARDLIST_NODE_
#include<myforwardlist.h>
#include<forwardlist_iterator.h>

class list;
class list_iterator;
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
#endif
