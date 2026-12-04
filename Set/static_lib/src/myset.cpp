#include<myset.h>

// Constructor of avl_set_node 
avl_set::avl_set_node::avl_set_node(int element)
{
this->element=element;
this->left=nullptr;
this->right=nullptr;
}

// private member of avl_set
int avl_set::get_height(avl_set_node *t)
{
if(!t)return 0;
int left_height=get_height(t->left);
int right_height=get_height(t->right);
if(left_height>right_height)return left_height+1;
else return right_height+1;
}

void avl_set::copy_tree(avl_set_node *root)
{
if(!root)
{
this->root=nullptr;
return;
}
avl_set_node *oque,*cque;
queue<avl_set_node*>c_que;
queue<avl_set_node*>o_que;
int how_many_added,x,i;
how_many_added=1;
o_que.push(root);
this->root=new avl_set_node(root->element);
c_que.push(this->root);
while(!o_que.empty())
{
x=0;
for(i=1;i<=how_many_added;++i)
{
oque=o_que.front();
cque=c_que.front();
o_que.pop();
c_que.pop();
if(oque->left)
{
cque->left=new avl_set_node(oque->left->element);
o_que.push(oque->left);
c_que.push(cque->left);
++x;
}
if(oque->right)
{
cque->right=new avl_set_node(oque->right->element);
o_que.push(oque->right);
c_que.push(cque->right);
++x;
}
}
how_many_added=x;
}
}

void avl_set::balance_it(stack<avl_set_node *>&stk)
{
if(stk.empty())return;
avl_set_node *t,*p,*j,*p1,*p2,**ptr2ptr,*right_child,*left_child;
int left_height,right_height,diff;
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
j=stk.top();
if(j->left==t)ptr2ptr=&(j->left);
else ptr2ptr=&(j->right);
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
if(!root)return;
int how_many_added=1;
int counter,i;
queue<avl_set_node*>que;
que.push(root);
while(!que.empty())
{
counter=0;
for(i=1;i<=how_many_added;++i)
{
t=que.front();
que.pop();
if(t->left)
{
que.push(t->left);
++counter;
}
if(t->right)
{
que.push(t->right);
++counter;
}
delete t;
}
how_many_added=counter;
}
}

// Access operator
int& avl_set::iterator_avl_set::operator*()
{
if(stk.empty())throw runtime_error("iterator is at end");
return stk.top()->element;
}

int avl_set::iterator_avl_set::operator->()
{
if(stk.empty())throw runtime_error("iterator is at end");
return stk.top()->element;
}

// Increament operator
void avl_set::iterator_avl_set::operator++()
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

void avl_set::iterator_avl_set::operator++(int)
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
bool avl_set::iterator_avl_set::operator==(const iterator_avl_set&other)const
{
return this->stk.size()==other.stk.size();
}

bool avl_set::iterator_avl_set::operator!=(const iterator_avl_set&other)const
{
return this->stk.size()!=other.stk.size();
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
if(other.root)
{
this->copy_tree(other.root);
this->node_count=other.node_count;
}
}

avl_set::avl_set(avl_set&&other)
{
this->root=nullptr;
this->node_count=0;
if(other.root)
{
this->copy_tree(other.root);
this->node_count=other.node_count;
other.clear();
}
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
if(!this->root && !other.root)return *this;
if(!this->root)
{
this->copy_tree(other.root);
this->node_count=other.node_count;
return *this;
}
if(!other.root)
{
this->clear();
return *this;
}
this->clear();
this->copy_tree(other.root);
this->node_count=other.node_count;
return *this;
}

avl_set& avl_set::operator=(avl_set&&other)
{
if(!this->root && !other.root)return *this;
if(!this->root)
{
this->copy_tree(other.root);
this->node_count=other.node_count;
other.clear();
return *this;
}
if(!other.root)
{
this->clear();
return *this;
}
this->copy_tree(other.root);
this->node_count=other.node_count;
other.clear();
return *this;
}

avl_set& avl_set::operator=(initializer_list<int>list)
{
if(!this->root && list.size()<=0)return *this;
if(!this->root)
{
for(auto n:list)this->insert(n);
return *this;
}
if(list.size()<=0)
{
this->clear();
return *this;
}
for(auto n:list)this->insert(n);
return *this;
}

// Capacity
bool avl_set::empty()
{
return (this->node_count==0 && !this->root);
}

int avl_set::size()
{
return this->node_count;
}

// Modifiers 
void avl_set::insert(int element)
{
avl_set_node *t,*j,*p;
stack<avl_set_node*>stk;
if(!this->root)
{
this->root=new avl_set_node(element);
++this->node_count;
return;
}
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
if(j->element<element)j->right=p;
else j->left=p;
this->balance_it(stk);
}

void avl_set::erase(int element)
{
if(!this->root)return;
avl_set_node *t,*j,**ptr2ptr,*p1,*p2;
stack<avl_set_node*>stk;
t=this->root;
while(t)
{
if(t->element==element)break;
stk.push(t);
j=t;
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
if(t==j->left)ptr2ptr=&(j->left);
else ptr2ptr=&(j->right);
}
if(t->left==t->right)
{
*ptr2ptr=nullptr;
--this->node_count;
balance_it(stk);
return;
}

stack<avl_set_node*>tmpstk;

if(t->right)    // successor
{
p1=t->right;
while(p1->left)
{
tmpstk.push(p1);
p2=p1;
p1=p1->left;
}
if(p1==t->right)
{
p1->left=t->left;
}
else
{
p2->left=p1->right;
p1->right=t->right;
p1->left=t->left;
}
}
else
{
p1=t->left;
while(p1->right)
{
tmpstk.push(p1);
p2=p1;
p1=p1->right;
}
if(p1==t->left)
{
p1->right=t->right;
}
else
{
p2->right=p1->left;
p1->right=t->right;
p1->left=t->left;
}
}
*ptr2ptr=p1;
delete t;
--this->node_count;
stk.push(p1);
while(!tmpstk.empty())
{
stk.push(tmpstk.top());
tmpstk.pop();
}
balance_it(stk);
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
if(t->element>element)t=t->left;
else t=t->right;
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
if(t->element>element)t=t->left;
else t=t->right;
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
if(t->element>element)t=t->left;
else t=t->right;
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
avl_set_node *t;
int how_many_added=1;
int counter,i;
queue<avl_set_node*>que;
que.push(this->root);
while(!que.empty())
{
counter=0;
for(i=1;i<=how_many_added;++i)
{
t=que.front();
que.pop();
cout<<" "<<t->element<<" ";
if(t->left)
{
que.push(t->left);
++counter;
}
if(t->right)
{
que.push(t->right);
++counter;
}
}
how_many_added=counter;
cout<<endl;
}
}

