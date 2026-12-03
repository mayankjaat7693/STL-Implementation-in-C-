#include<myset.h>

// Constructor of avl_set_node 
avl_set::avl_set_node::avl_set_node(int element)
{
this->element=element;
this->right=nullptr;
this->left=nullptr;
}

// Constructor of iterator 
avl_set::iterator_avl_set::iterator_avl_set()
{

}

// Access operator
int& avl_set::iterator_avl_set::operator*()
{
if(this->stk.empty())throw new runtime_error("iterator is it end");
return this->stk.top()->element;
}

int avl_set::iterator_avl_set::operator->()
{
if(this->stk.empty())throw new  runtime_error("iterator is it end");
return this->stk.top()->element;
}

// Increament operator
void avl_set::iterator_avl_set::operator++()
{
//if(this->stk.empty())throw runtime_error("iterator is it end");
if(this->stk.empty())return;
avl_set_node *t;
t=this->stk.top();
this->stk.pop();
t=t->right;
while(t)
{
this->stk.push(t);
t=t->left;
}
}

avl_set::iterator_avl_set avl_set::iterator_avl_set::operator++(int)
{
//if(this->stk.empty())throw runtime_error("iterator is it end");
iterator_avl_set iter;
if(this->stk.empty())return iter;
iter=*this;
avl_set_node *t;
t=this->stk.top();
this->stk.pop();
t=t->right;
while(t)
{
this->stk.push(t);
t=t->left;
}
return iter;
}

// Compare operator
bool avl_set::iterator_avl_set::operator==(const iterator_avl_set&other)const
{
if(this->stk.empty() && other.stk.empty())return true;
return this->stk.top()==other.stk.top();
}

bool avl_set::iterator_avl_set::operator!=(const iterator_avl_set&other)const
{
if(this->stk.empty() && other.stk.empty())return true;
return !(*this==other);
}

// private member of avl_set
size_t avl_set::get_height(avl_set_node *t)
{
if(!t)return 0;
size_t left_height=get_height(t->left);
size_t right_height=get_height(t->right);
if(left_height>right_height)return left_height+1;
else return right_height+1;
}

void avl_set::copy_tree(avl_set_node *root)
{
if(!root)return;
avl_set_node   *cq,*oq;
size_t how_many_added=1;
size_t counter;
queue<avl_set_node *>c_que;
queue<avl_set_node *>o_que;
o_que.push(root);
this->root=new avl_set_node(root->element);
cq=this->root;
c_que.push(cq);
while(1)
{
counter=0;
for(int i=1;i<=how_many_added;++i)
{
oq=o_que.front();
o_que.pop();
cq=c_que.front();
c_que.pop();
if(oq->left)
{
cq->left=new avl_set_node(oq->left->element);
c_que.push(cq);
o_que.push(oq);
++counter;
}
if(cq->right)
{
cq->right=new avl_set_node(oq->right->element);
c_que.push(cq);
o_que.push(oq);
++counter;
}
}
how_many_added=counter;
}
}

void avl_set::balance_it(stack<avl_set_node *>&stk)
{
if(stk.empty())return;
avl_set_node *t,*p,*parent,**ptr2ptr,*right_child,*left_child;
size_t left_height,right_height,diff;
while(!stk.empty())
{
t=stk.top();
stk.pop();
left_height=get_height(t->left);
right_height=get_height(t->right);
diff=left_height-right_height;
if(diff>=-1 && diff<=1)continue;
if(stk.empty())ptr2ptr=&(this->root);
else 
{
parent=stk.top();
if(parent->left==t)ptr2ptr=&(parent->left);
else ptr2ptr=&(parent->right);
}
if(right_height>left_height)
{
right_child=t->right;
if(get_height(right_child->left)>get_height(right_child->right))
{
p=right_child->left;
right_child->left=p->right;
p->right=right_child;
t->right=p;
}
right_child=t->right;
t->right=right_child->left;
right_child->left=t;
*ptr2ptr=right_child;
}
else
{
left_child=t->left;
if(get_height(left_child->right)>get_height(left_child->left))
{
p=left_child->right;
left_child->right=p->left;
p->left=left_child;
t->left=p;
}
left_child=t->left;
t->left=left_child->right;
left_child->right=t;
*ptr2ptr=left_child;
}
}
}

void avl_set::_clear(avl_set_node *t)
{
if(!t)return;
queue<avl_set_node *>que;
size_t how_many_added=1;
size_t x;
que.push(t);
while(!que.empty())
{
x=0;
for(int i=1;i<=how_many_added;++i)
{
t=que.front();
que.pop();
if(t->left)
{
que.push(t->left);
++x;
}
if(t->right)
{
que.push(t->right);
++x;
}
}
delete t;
how_many_added=x;
}
}

// Constructor of avl_set class
avl_set::avl_set()
{
this->root=nullptr;
this->node_count=0;
}

avl_set::avl_set(const avl_set&other)
{
this->root=nullptr;
this->node_count=0;
this->node_count=other.node_count;
this->copy_tree(other.root);
}

avl_set::avl_set(avl_set&&other)
{
this->root=other.root;
this->node_count=other.node_count;
other.root=nullptr;
other.node_count=0;
}

avl_set::avl_set(initializer_list<int>list)
{
this->root=nullptr;
this->node_count=0;
if(list.size()>0)
{
for(auto n:list)this->insert(n);
}
}

// Destructor 
avl_set::~avl_set()
{
this->clear();
}

// Assignment Operators
avl_set& avl_set::operator=(const avl_set&other)
{
if(!this->root && other.root)return *this;
if(!other.root)
{
this->root=nullptr;
this->node_count=0;
return *this;
}
if(!this->root)
{
this->root=nullptr;
this->node_count=0;
this->copy_tree(other.root);
this->node_count=other.node_count;
return *this;
}
this->clear();
this->node_count=other.node_count;
this->copy_tree(other.root);
return *this;
}


avl_set& avl_set::operator=(avl_set&&other)
{
if(this->root && other.root)return *this;
if(!other.root)
{
this->root=nullptr;
this->node_count=0;
return *this;
}
if(!this->root)
{
this->root=other.root;
this->node_count=other.node_count;
other.root=nullptr;
other.node_count=0;
return *this;
}
this->clear();
this->node_count=other.node_count;
this->copy_tree(other.root);
return *this;
}

avl_set& avl_set::operator=(initializer_list<int>list)
{
if(!this->root && list.size()<=0)return *this;
if(!this->root)
{
for(auto n:list)this->insert(n);
}
return *this;
}

// Capacity
bool avl_set::empty()
{
return this->node_count==0;
}

size_t avl_set::size()
{
return this->node_count;
}

// Modifiers 
void avl_set::insert(int element)
{
stack<avl_set_node *>stk;
avl_set_node *t,*j,*p;
t=this->root;
while(t)
{
if(t->element==element)return;
j=t;
stk.push(t);
if(t->element>element)t=t->left;
else t=t->right;
}
p=new avl_set_node(element);
++this->node_count;
if(!this->root)this->root=p;
else
{
if(j->left==t)j->left=p;
else j->right=p;
}
this->balance_it(stk);
}

void avl_set::erase(int element)
{
if(!this->root)return;
avl_set_node *t,*j,**ptr2ptr,*parent,*p1,*p2;
stack<avl_set_node*>stk;
t=this->root;
while(t)
{
if(t->element==element)break;
j=t;
stk.push(t);
if(t->element>element)t=t->left;
else t=t->right;
}
if(!t)
{
while(!stk.empty())stk.pop();
return;
}
if(t==this->root)ptr2ptr=&(this->root);
else 
{
if(j->right==t)ptr2ptr=&(j->right);
else ptr2ptr=&(j->left);
}
if(t->right)
{
p1=t->right;
while(p1->left)
{
p2=p1;
p1=p1->left;
}
if(p1==t->right)
{
p1->left=t->left;
*ptr2ptr=p1;
}
else
{
p2->left=p1->right;
p1->right=t->right;
p1->left=t->left;
*ptr2ptr=p1;
}
}
else
{
p1=t->left;
while(t->right)
{
p2=p1;
p1=p1->right;
}
if(p1==t->left)
{
p1->right=t->right;
*ptr2ptr=p1;
}
else
{
p2->right=p1->left;
p1->left=t->left;
p1->right=p1->right;
*ptr2ptr=p1;
}
}
--this->node_count;
delete t;
this->balance_it(stk);
}

void avl_set::clear()
{
this->_clear(this->root);
this->root=nullptr;
this->node_count=0;
}

// Lookup 
bool avl_set::find(int element)
{
if(!this->root)return false;
avl_set_node *t;
t=this->root;
while(t)
{
if(t->element==element)return true;
if(t->element<element)t=t->right;
else t=t->left;
}
return false;
}

int avl_set::count(int element)
{
if(!this->root)return 0;
avl_set_node *t;
t=this->root;
while(t)
{
if(t->element==element)return 1;
if(t->element<element)t=t->right;
else t=t->left;
}
return 0;
}

bool avl_set::contains(int element)
{
if(!this->root)return false;
avl_set_node *t;
t=this->root;
while(t)
{
if(t->element==element)return true;
if(t->element<element)t=t->right;
else t=t->left;
}
return false;
}

// Iterators 
avl_set::iterator_avl_set avl_set::begin()
{
iterator_avl_set iter;
if(!this->root)return iter;
avl_set_node *t;
t=this->root;
while(t)
{
iter.stk.push(t);
t=t->left;
}
return iter;
}

avl_set::iterator_avl_set avl_set::end()
{
iterator_avl_set iter;
return iter;
}

void avl_set::level_order_traversal()
{
if(!this->root)return;
queue<avl_set_node*>que;
avl_set_node *t;
size_t how_many_added=1;
size_t x;
que.push(this->root);
while(!que.empty())
{
x=0;
for(int i=1;i<=how_many_added;++i)
{
t=que.front();
que.pop();
cout<<"  "<<t->element<<"   ";
if(t->left)
{
que.push(t->left);
++x;
}
if(t->right)
{
que.push(t->right);
++x;
}
}
how_many_added=x;
cout<<"\n";
}
}
