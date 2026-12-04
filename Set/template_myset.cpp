#include<iostream>
#include<cstdint>
#include<stack>
#include<queue>

using namespace std;

template<typename T>
class avl_set
{
private :
class avl_set_node
{
private :
T element;
avl_set_node *left;
avl_set_node *right;
public:
// Constructor of avl_set_node 
avl_set_node(T element);          
friend class iterator_avl_set;
friend class avl_set;
};
// private member of avl_set
avl_set_node *root;
int node_count;
int get_height(avl_set_node *t);
void copy_tree(avl_set_node *root);
void balance_it(stack<avl_set_node *>&stk);
void _clear(avl_set_node *t);
public:
class iterator_avl_set
{
private :
stack<avl_set_node *>stk;
public :
// Access operator
T& operator*();
T operator->();

// Increament operator
void operator++();
void operator++(int);

// Compare operator
bool operator==(const iterator_avl_set&other)const;
bool operator!=(const iterator_avl_set&other)const;
friend class avl_set_node;
friend class avl_set;
};

// Constructor of avl_set class
avl_set();
avl_set(const avl_set&other);
avl_set(avl_set&&other);
avl_set(initializer_list<T>list);

// Destructor 
~avl_set();

// Assignment Operators
avl_set& operator=(const avl_set&other);
avl_set& operator=(avl_set&&other);
avl_set& operator=(initializer_list<T>list);

// Capacity
bool empty();
int size();

// Modifiers 
void insert(T element);
void erase(T element);
void clear();

// Lookup 
bool find(T element);
int count(T element);
bool contains(T element);
 
// Iterators 
iterator_avl_set begin();
iterator_avl_set end();
void level_order_traversal();
};

// Constructor of avl_set_node 
template<typename T>
avl_set<T>::avl_set_node::avl_set_node(T element)
{
this->element=element;
this->left=nullptr;
this->right=nullptr;
}

// private member of avl_set
template<typename T>
int avl_set<T>::get_height(avl_set_node *t)
{
if(!t)return 0;
int left_height=get_height(t->left);
int right_height=get_height(t->right);
if(left_height>right_height)return left_height+1;
else return right_height+1;
}

template<typename T>
void avl_set<T>::copy_tree(avl_set_node *root)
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

template<typename T>
void avl_set<T>::balance_it(stack<avl_set_node *>&stk)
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

template<typename T>
void avl_set<T>::_clear(avl_set_node *t)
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
template<typename T>
T& avl_set<T>::iterator_avl_set::operator*()
{
if(stk.empty())throw runtime_error("iterator is at end");
return stk.top()->element;
}

template<typename T>
T avl_set<T>::iterator_avl_set::operator->()
{
if(stk.empty())throw runtime_error("iterator is at end");
return stk.top()->element;
}

// Increament operator
template<typename T>
void avl_set<T>::iterator_avl_set::operator++()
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

template<typename T>
void avl_set<T>::iterator_avl_set::operator++(int)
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
template<typename T>
bool avl_set<T>::iterator_avl_set::operator==(const iterator_avl_set&other)const
{
return this->stk.size()==other.stk.size();
}

template<typename T>
bool avl_set<T>::iterator_avl_set::operator!=(const iterator_avl_set&other)const
{
return this->stk.size()!=other.stk.size();
}

// Constructor of avl_set class
template<typename T>
avl_set<T>::avl_set()
{
this->root=nullptr;
this->node_count=0;
}

template<typename T>
avl_set<T>::avl_set(const avl_set<T>&other)
{
this->root=nullptr;
this->node_count=0;
if(other.root)
{
this->copy_tree(other.root);
this->node_count=other.node_count;
}
}

template<typename T>
avl_set<T>::avl_set(avl_set<T>&&other)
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

template<typename T>
avl_set<T>::avl_set(initializer_list<T>list)
{
this->root=nullptr;
this->node_count=0;
if(list.size()>0)
{
for(auto n:list)this->insert(n);
}
}

// Destructor 
template<typename T>
avl_set<T>::~avl_set()
{
this->clear();
}

// Assignment Operators
template<typename T>
avl_set<T>& avl_set<T>::operator=(const avl_set<T>&other)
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

template<typename T>
avl_set<T>& avl_set<T>::operator=(avl_set<T>&&other)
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

template<typename T>
avl_set<T>& avl_set<T>::operator=(initializer_list<T>list)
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
template<typename T>
bool avl_set<T>::empty()
{
return (this->node_count==0 && !this->root);
}

template<typename T>
int avl_set<T>::size()
{
return this->node_count;
}

// Modifiers 
template<typename T>
void avl_set<T>::insert(T element)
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

template<typename T>
void avl_set<T>::erase(T element)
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

template<typename T>
void avl_set<T>::clear()
{
this->_clear(this->root);
this->root=nullptr;
this->node_count=0;
}

// Lookup 
template<typename T>
bool avl_set<T>::find(T element)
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

template<typename T>
int avl_set<T>::count(T element)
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

template<typename T>
bool avl_set<T>::contains(T element)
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
template<typename T>
typename avl_set<T>::iterator_avl_set avl_set<T>::begin()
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

template<typename T>
typename avl_set<T>::iterator_avl_set avl_set<T>::end()
{
iterator_avl_set iter;
return iter;
}

template<typename T>
void avl_set<T>::level_order_traversal()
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

int main()
{
cout<<"==== Create int type List object ===="<<endl;
avl_set<int> l1;
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
cout<<"level oreder: "<<endl;
l1.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Insert data ===="<<endl;
l1.insert(10);
l1.insert(20);
l1.insert(30);
l1.insert(40);
l1.insert(50);
l1.insert(5);
l1.insert(1);
l1.insert(13);
l1.insert(9);
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
for(auto n:l1)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l1.level_order_traversal();
cout<<"----------------------"<<endl;
l1.erase(9);
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
for(auto n:l1)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l1.level_order_traversal();
cout<<"----------------------"<<endl;
l1.erase(40);
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
for(auto n:l1)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l1.level_order_traversal();
cout<<"----------------------"<<endl;
l1.erase(20);
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
for(auto n:l1)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l1.level_order_traversal();
cout<<"----------------------"<<endl;
avl_set<int> l2(l1);
cout<<"==== Copy constructor ===="<<endl;
for(auto n:l2)cout<<n<<endl;
cout<<"Size: "<<l2.size()<<endl;
cout<<"Empty: "<<l2.empty()<<endl;
cout<<"level oreder: "<<endl;
l2.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Move constructor ===="<<endl;
avl_set<int> l3(move(l1));
for(auto n:l3)cout<<n<<endl;
cout<<"Size: "<<l3.size()<<endl;
cout<<"Empty: "<<l3.empty()<<endl;
cout<<"level oreder: "<<endl;
l3.level_order_traversal();
cout<<"----------------------"<<endl;
for(auto n:l1)cout<<n<<endl;
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
cout<<"level oreder: "<<endl;
l1.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Initializer constructor ===="<<endl;
avl_set<int> l4(initializer_list{34,45,2,5,6,8,2,8});
for(auto n:l4)cout<<n<<endl;
cout<<"Size: "<<l4.size()<<endl;
cout<<"Empty: "<<l4.empty()<<endl;
cout<<"level oreder: "<<endl;
l4.level_order_traversal();
cout<<"----------------------"<<endl;
avl_set<int> l5;
l5=l2;
cout<<"==== Copy Assignemnt ===="<<endl;
for(auto n:l5)cout<<n<<endl;
cout<<"Size: "<<l5.size()<<endl;
cout<<"Empty: "<<l5.empty()<<endl;
cout<<"level oreder: "<<endl;
l5.level_order_traversal();
cout<<"----------------------"<<endl;
avl_set<int>l6;
l6=move(l2);
cout<<"==== Move Assignment ===="<<endl;
for(auto n:l6)cout<<n<<endl;
cout<<"Size: "<<l6.size()<<endl;
cout<<"Empty: "<<l6.empty()<<endl;
cout<<"level oreder: "<<endl;
l6.level_order_traversal();
cout<<"----------------------"<<endl;
for(auto n:l2)cout<<n<<endl;
cout<<"Size: "<<l2.size()<<endl;
cout<<"Empty: "<<l2.empty()<<endl;
cout<<"level oreder: "<<endl;
l2.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Initializer constructor ===="<<endl;
avl_set<int> l7;
l7=(initializer_list{34,45,2,5,6,8,2,8});
for(auto n:l7)cout<<n<<endl;
cout<<"Size: "<<l7.size()<<endl;
cout<<"Empty: "<<l7.empty()<<endl;
cout<<"level oreder: "<<endl;
l7.level_order_traversal();
cout<<"----------------------"<<endl;

cout<<"==== Create String type List object ===="<<endl;
avl_set<string> l11;
cout<<"Size: "<<l11.size()<<endl;
cout<<"Empty: "<<l11.empty()<<endl;
cout<<"level oreder: "<<endl;
l11.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Insert data ===="<<endl;
l11.insert("Ujjain");
l11.insert("Indore");
l11.insert("Delhi");
l11.insert("Mumbai");
l11.insert("Pune");
l11.insert("Agra");
l11.insert("Nagpur");
l11.insert("Bhopal");
l11.insert("Noida");
cout<<"Size: "<<l11.size()<<endl;
cout<<"Empty: "<<l11.empty()<<endl;
for(auto n:l11)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l11.level_order_traversal();
cout<<"----------------------"<<endl;
l11.erase("Agra");
cout<<"Size: "<<l11.size()<<endl;
cout<<"Empty: "<<l11.empty()<<endl;
for(auto n:l11)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l11.level_order_traversal();
cout<<"----------------------"<<endl;
l11.erase("Nagpur");
cout<<"Size: "<<l11.size()<<endl;
cout<<"Empty: "<<l11.empty()<<endl;
for(auto n:l11)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l11.level_order_traversal();
cout<<"----------------------"<<endl;
l11.erase("Pune");
cout<<"Size: "<<l11.size()<<endl;
cout<<"Empty: "<<l11.empty()<<endl;
for(auto n:l11)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l11.level_order_traversal();
cout<<"----------------------"<<endl;
avl_set<string> l12(l11);
cout<<"==== Copy constructor ===="<<endl;
for(auto n:l12)cout<<n<<endl;
cout<<"Size: "<<l12.size()<<endl;
cout<<"Empty: "<<l12.empty()<<endl;
cout<<"level oreder: "<<endl;
l12.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Move constructor ===="<<endl;
avl_set l13(move(l11));
for(auto n:l13)cout<<n<<endl;
cout<<"Size: "<<l13.size()<<endl;
cout<<"Empty: "<<l13.empty()<<endl;
cout<<"level oreder: "<<endl;
l13.level_order_traversal();
cout<<"----------------------"<<endl;
for(auto n:l11)cout<<n<<endl;
cout<<"Size: "<<l11.size()<<endl;
cout<<"Empty: "<<l11.empty()<<endl;
cout<<"level oreder: "<<endl;
l11.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Initializer constructor ===="<<endl;
avl_set<char> l14(initializer_list{'A','Z','R','I','W','D','S','V'});
for(auto n:l14)cout<<n<<endl;
cout<<"Size: "<<l14.size()<<endl;
cout<<"Empty: "<<l14.empty()<<endl;
cout<<"level oreder: "<<endl;
l14.level_order_traversal();
cout<<"----------------------"<<endl;
avl_set<string> l15;
l15=l12;
cout<<"==== Copy Assignemnt ===="<<endl;
for(auto n:l15)cout<<n<<endl;
cout<<"Size: "<<l15.size()<<endl;
cout<<"Empty: "<<l15.empty()<<endl;
cout<<"level oreder: "<<endl;
l15.level_order_traversal();
cout<<"----------------------"<<endl;
avl_set<string> l16;
l16=move(l12);
cout<<"==== Move Assignment ===="<<endl;
for(auto n:l16)cout<<n<<endl;
cout<<"Size: "<<l16.size()<<endl;
cout<<"Empty: "<<l16.empty()<<endl;
cout<<"level oreder: "<<endl;
l16.level_order_traversal();
cout<<"----------------------"<<endl;
for(auto n:l12)cout<<n<<endl;
cout<<"Size: "<<l12.size()<<endl;
cout<<"Empty: "<<l12.empty()<<endl;
cout<<"level oreder: "<<endl;
l12.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Initializer constructor ===="<<endl;
avl_set<char> l17;
l17=(initializer_list{'l','b','y','c','t','u','z','c'});
for(auto n:l17)cout<<n<<endl;
cout<<"Size: "<<l17.size()<<endl;
cout<<"Empty: "<<l17.empty()<<endl;
cout<<"level oreder: "<<endl;
l17.level_order_traversal();
cout<<"----------------------"<<endl;
return 0;
}
