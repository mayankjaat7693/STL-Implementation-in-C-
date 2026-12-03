#include<myforwardlist.h>
list::list_iterator::list_iterator(list_node *_list,size_t index)
{
this->_list=_list;
this->index=index;
}

// Access operators
int& list::list_iterator::operator*()
{
return *(this->_list->element);
}

int& list::list_iterator::operator->()
{
return *(this->_list->element);
}

// Increament/Decreament operators
void list::list_iterator::operator++()
{
if(this->_list)
{
++this->index;
this->_list=this->_list->next;
}
}
void list::list_iterator::operator++(int)
{
if(this->_list)
{
this->index++;
this->_list=this->_list->next;
}
}
// Compare Operators
bool list::list_iterator::operator==(const list::list_iterator&other) const
{
return this->index==other.index;
}

bool list::list_iterator::operator!=(const list::list_iterator&other) const
{
return this->index!=other.index;
}

