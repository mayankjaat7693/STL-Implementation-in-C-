#include<mylist.h>
#include<list_iterator.h>
#include<list_node.h>

list_iterator::list_iterator(list_node *_list,size_t index)
{
this->_list=_list;
this->index=index;
}

// Access operators
int& list_iterator::operator*()
{
return *(this->_list->element);
}

int& list_iterator::operator->()
{
return *(this->_list->element);
}

// Increament/Decreament operators
void list_iterator::operator++()
{
if(this->_list)
{
++this->index;
this->_list=this->_list->next;
}
}
void list_iterator::operator++(int)
{
if(this->_list)
{
this->index++;
this->_list=this->_list->next;
}
}
// Compare Operators
bool list_iterator::operator==(const list_iterator&other) const
{
return this->_list==other._list;
}

bool list_iterator::operator!=(const list_iterator&other) const
{
return this->index!=other.index;
}


