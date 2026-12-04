#include<myset.h>
#include<set_node.h>

class avl_set;
// Constructor of avl_set_node 
avl_set_node::avl_set_node(int element)
{
this->element=element;
this->left=nullptr;
this->right=nullptr;
}
