#include<myset.h>
#include<set_node.h>
#include<set_iterator.h>

class avl_set_node;
class avl_set;
// Access operator
int& avl_set_iterator::operator*()
{
if(stk.empty())throw runtime_error("iterator is at end");
return stk.top()->element;
}

int avl_set_iterator::operator->()
{
if(stk.empty())throw runtime_error("iterator is at end");
return stk.top()->element;
}

// Increament operator
void avl_set_iterator::operator++()
{
if(stk.empty())throw runtime_error("iterator is at end");
avl_set_node *t;
t=stk.top();
stk.pop();
t=t->right;
while(t)
{
stk.push(t);
t=t->left;
}
}

void avl_set_iterator::operator++(int)
{
if(stk.empty())throw runtime_error("iterator is at end");
avl_set_node *t;
t=stk.top();
stk.pop();
t=t->right;
while(t)
{
stk.push(t);
t=t->left;
}
}

// Compare operator
bool avl_set_iterator::operator==(const avl_set_iterator&other)const
{
return this->stk.size()==other.stk.size();
}

bool avl_set_iterator::operator!=(const avl_set_iterator&other)const
{
return this->stk.size()==other.stk.size();
}

