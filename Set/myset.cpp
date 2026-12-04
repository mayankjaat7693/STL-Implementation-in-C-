#include<iostream>
#include<stack>
#include<queue>
using namespace std;

class avl_set
{
class avl_set_node
{
int data;
avl_set_node *left;
avl_set_node *right;
public:
avl_set_node(int data);
friend class avl_set;
friend class avl_set_iterator;
};
class avl_set_iterator
{
stack<avl_set_node *>stk;
public:
void operator++();
void operator++(int);
int operator*();
bool operator!=(avl_set_iterator other);
bool operator==(avl_set_iterator other);
friend class avl_set;
};
avl_set_node *root;
unsigned int node_count;
int get_height(avl_set_node *t);
void balance_it(stack<avl_set_node *>&stk);
void copy_tree(avl_set_node *root);
void _clear();
public:
avl_set();
avl_set(const avl_set&other);
avl_set(avl_set&&other);
~avl_set();
avl_set& operator=(const avl_set&other);
avl_set& operator=(avl_set&&other);
void insert(int data);
bool contains(int data);
void erase(int data);
void clear();
avl_set_iterator begin();
avl_set_iterator end();
void level_order_traversal();
int size();
};

int avl_set::get_height(avl_set_node *t)
{
if(!t)return 0;
int left_height=get_height(t->left);
int right_height=get_height(t->right);
if(left_height>right_height)return left_height+1;
else return right_height+1;
}

void avl_set::balance_it(stack<avl_set_node *>&stk)
{
avl_set_node *t,*left_child,*right_child,*parent,*p1,**ptr2ptr;
int left_height,right_height,diff;
if(stk.empty())return;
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
else if(parent->right==t)ptr2ptr=&(parent->right);
}
if(left_height<right_height)
{
right_child=t->right;
if(get_height(right_child->right)<get_height(right_child->left))
{
p1=right_child->left;
right_child->left=p1->right;
p1->right=right_child;
t->right=p1;
}
right_child=t->right;
t->right=right_child->left;
right_child->left=t;
*ptr2ptr=right_child;
}
else
{
left_child=t->left;
if(get_height(left_child->left)<get_height(left_child->right))
{
p1=left_child->right;
left_child->right=p1->left;
p1->left=left_child;
t->left=p1;
}
left_child=t->left;
t->left=left_child->right;
left_child->right=t;
*ptr2ptr=left_child;
}
}
}

void avl_set::copy_tree(avl_set_node *root)
{
queue<avl_set_node *>o_que;
queue<avl_set_node *>c_que;
avl_set_node *oq,*cq;
int how_many_added=1;
int i,counter;
oq=root;
this->root=new avl_set_node(root->data);
c_que.push(this->root);
o_que.push(root);
while(!o_que.empty())
{
counter=0;
for(i=1;i<=how_many_added;++i)
{
oq=o_que.front();
cq=c_que.front();
o_que.pop();
c_que.pop();
if(oq->left)
{
cq->left=new avl_set_node(oq->left->data);
c_que.push(cq->left);
o_que.push(oq->left);
counter++;
}
if(oq->right)
{
cq->right=new avl_set_node(oq->right->data);
c_que.push(cq->right);
o_que.push(oq->right);
counter++;
}
}
how_many_added=counter;
}
}

void avl_set::_clear()
{
if(!this->root)return;
queue<avl_set_node *>que;
avl_set_node *t;
int how_many_added=1;
int counter;
t=this->root;
que.push(t);
while(!que.empty())
{
counter=0;
for(int i=1;i<=how_many_added;++i)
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

avl_set::avl_set_node::avl_set_node(int data)
{
this->data=data;
this->left=nullptr;
this->right=nullptr;
}
void avl_set::avl_set_iterator::operator++()
{
if(this->stk.empty())return;
avl_set_node *t;
t=this->stk.top();
t=t->right;
this->stk.pop();
while(t)
{
this->stk.push(t);
t=t->left;
}
}

void avl_set::avl_set_iterator::operator++(int)
{
if(this->stk.empty())throw runtime_error("iterator is at end");
avl_set_node *t;
t=this->stk.top();
t=t->right;
this->stk.pop();
while(t)
{
this->stk.push(t);
t=t->left;
}
}

int avl_set::avl_set_iterator::operator*()
{
if(this->stk.empty())throw runtime_error("iterator is at end");
return this->stk.top()->data;
}

bool avl_set::avl_set_iterator::operator!=(avl_set_iterator other)
{
return this->stk.size()!=other.stk.size();
}

bool avl_set::avl_set_iterator::operator==(avl_set_iterator other)
{
return this->stk.size()==other.stk.size();
}

avl_set::avl_set()
{
this->root=nullptr;
this->node_count=0;
}

avl_set::avl_set(const avl_set&other)
{
this->root=nullptr;
this->node_count=0;
this->copy_tree(other.root);
this->node_count=other.node_count;
}

avl_set::avl_set(avl_set&&other)
{
this->root=other.root;
this->node_count=other.node_count;
other.root=nullptr;
other.node_count=0;
}

avl_set::~avl_set()
{
delete []this->root;
}

avl_set& avl_set::operator=(const avl_set&other)
{
this->clear();
this->root=nullptr;
this->node_count=0;
this->copy_tree(other.root);
this->node_count=other.node_count;
return *this;
}

avl_set& avl_set::operator=(avl_set&&other)
{
this->clear();
this->root=other.root;
this->node_count=other.node_count;
other.root=nullptr;
other.node_count=0;
return *this;
}

void avl_set::insert(int data)
{
avl_set_node *t,*j;
stack<avl_set_node *>stk;
if(!this->root)
{
t=new avl_set_node(data);
this->root=t;
this->node_count++;
return;
}
t=this->root;
while(t)
{
if(t->data==data)return;
stk.push(t);
j=t;
if(t->data>data)t=t->left;
else t=t->right;
}
t=new avl_set_node(data);
this->node_count++;
if(j->data>data)j->left=t;
else j->right=t;
this->balance_it(stk);
}

bool avl_set::contains(int data)
{
if(!this->root)return false;
avl_set_node *t;
t=this->root;
while(t)
{
if(t->data==data)return true;
if(t->data>data)t=t->left;
else t=t->right;
}
return false;
}

void avl_set::erase(int data)
{
if(!this->root)return;
stack<avl_set_node *>stk;
avl_set_node *t,*j,*parent,**ptr2ptr,*p1,*p2;
t=this->root;
while(t)
{
if(t->data==data)break;
stk.push(t);
j=t;
if(t->data>data)t=t->left;
else t=t->right;
}
if(t==nullptr)
{
while(!stk.empty())stk.pop();
return;
}
if(t==this->root)ptr2ptr=&(this->root);
else if(j->right==t)ptr2ptr=&(j->right);
else ptr2ptr=&(j->left);
if(t->right==t->left)
{
*ptr2ptr=nullptr;
balance_it(stk);
delete t;
return;
}
stack<avl_set_node*>tmpstk;
if(t->right)
{
p1=t->right;
while(p1->left)
{
tmpstk.push(p1);
p2=p1;
p1=p1->left;
}
if(t->right==p1)
{
p1->left=t->left;
*ptr2ptr=p1;
this->node_count--;
delete t;
}
else
{
p2->left=p1->right;
p1->right=t->right;
p1->left=t->left;
*ptr2ptr=p1;
this->node_count--;
delete t;
}
while(!tmpstk.empty())
{
stk.push(tmpstk.top());
tmpstk.pop();
}
balance_it(stk);
}
else
{
p1=t->left;
while(p1->right)
{
p2=p1;
tmpstk.push(p1);
p1=t->right;
}
if(p1==t->left)
{
p1->right=t->right;
*ptr2ptr=p1;
this->node_count--;
delete t;
}
else
{
p2->right=p1->left;
p1->right=t->right;
p1->left=p1->left;
*ptr2ptr=p1;
this->node_count--;
delete t;
}
while(!tmpstk.empty())
{
stk.push(tmpstk.top());
tmpstk.pop();
}
balance_it(stk);
}
}

void avl_set::clear()
{
this->_clear();
this->root=nullptr;
this->node_count=0;
}

avl_set::avl_set_iterator avl_set::begin()
{
avl_set_iterator iter;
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

avl_set::avl_set_iterator avl_set::end()
{
avl_set_iterator iter;
return iter;
}

void avl_set::level_order_traversal()
{
if(!this->root)return;
avl_set_node *t;
queue<avl_set_node *>que;
int how_many_added=1;
int counter;
t=this->root;
que.push(t);
while(!que.empty())
{
counter=0;
for(int i=1;i<=how_many_added;++i)
{
t=que.front();
que.pop();
cout<<t->data<<" ";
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
cout<<endl;
how_many_added=counter;
}
}
int avl_set::size()
{
return node_count;
}

int main()
{
avl_set s1;
cout<<"===== S1 create and insert data ====="<<endl;
s1.insert(10);
s1.insert(20);
s1.insert(30);
s1.insert(40);
s1.insert(10);
s1.insert(40);
s1.insert(60);
s1.insert(70);
s1.insert(80);
s1.insert(90);
s1.insert(100);
s1.insert(880);
s1.level_order_traversal();
cout<<"-------------------------"<<endl;
cout<<"Size S1: "<<s1.size()<<endl;
cout<<"========================="<<endl;
cout<<"==== Find element ===="<<endl;
cout<<"find : 20 | 39 "<<endl;
cout<<"---------------"<<endl;
if(!s1.contains(20))
{
cout<<"Not contains 20"<<endl;
}else cout<<"Contains 20"<<endl;
cout<<"---------------"<<endl;
if(!s1.contains(39))
{
cout<<"Not contains 39"<<endl;
}else cout<<"Contains 39"<<endl;
cout<<"============="<<endl;
cout<<" Delete leaf node 880 "<<endl;
s1.erase(880);
s1.level_order_traversal();
cout<<"====================="<<endl;
cout<<"delete right 90"<<endl;
s1.erase(90);
s1.level_order_traversal();
cout<<"================="<<endl;
cout<<"delete left 20"<<endl;
s1.erase(20);
s1.level_order_traversal();
cout<<"================="<<endl;
cout<<" Copy S1 ==> S2 "<<endl;
avl_set s2(s1);
cout<<"S1 level order "<<endl;
s1.level_order_traversal();
cout<<"S2 level order "<<endl;
s2.level_order_traversal();
cout<<"==============="<<endl;
cout<<" Move S1 ==> S3"<<endl;
avl_set s3(move(s1));
cout<<"S1 level order "<<endl;
s1.level_order_traversal();
cout<<"S3 level order "<<endl;
s3.level_order_traversal();
cout<<"==============="<<endl;
cout<<" Copy Assignment S2 ==> S4 "<<endl;
avl_set s4;
s4=s2;
cout<<"S2 level order "<<endl;
s2.level_order_traversal();
cout<<"S4 level order "<<endl;
s4.level_order_traversal();
cout<<"==============="<<endl;
cout<<" Move S2 ==> S5"<<endl;
avl_set s5;
s5=move(s2);
cout<<"S2 level order "<<endl;
s2.level_order_traversal();
cout<<"S5 level order "<<endl;
s5.level_order_traversal();
cout<<"==============="<<endl;
cout<<"S5 level order "<<endl;
s5.clear();
s5.level_order_traversal();
cout<<"==============="<<endl;
return 0;
}

;
