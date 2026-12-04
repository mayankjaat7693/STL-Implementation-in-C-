#include<myforwardlist.h>
list_node::list_node()
{
this->element=new int[1];
this->next=nullptr;
this->pre=nullptr;
}

list_node::list_node(int element)
{
this->element=new int[1];
*this->element=element;
this->next=nullptr;
this->pre=nullptr;
}

