#include<iostream>
#include<cstdint>
using namespace std;
class list
{
private :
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

class list_iterator
{
private :
list_node *_list;
size_t index;
public :
// Constructors
list_iterator(list_node *_list,size_t index);

// Access operators
int& operator*();
int& operator->();

// Increament/Decreament operators
void operator++();
void operator++(int);
// Compare Operators
bool operator==(const list_iterator&other) const;
bool operator!=(const list_iterator&other) const;
friend class list;
};
int faltu;
size_t count;
list_node *head;
list_node *bottom;
public :
// Constructors 
list();
list(size_t count,const int&value);
list(const list&other);
list(list&&other);
list(initializer_list<int>ilist);

// Destructor
~list();

//Assignment Operators
list& operator=(const list&other);
list& operator=(list&&other);
list& operator=(initializer_list<int>ilist);

// Element Access
int& front();
int& back();
int& at(size_t pos);

// Iterators
list_iterator begin();
list_iterator end();

// Capacity
bool empty();
size_t size();
size_t max_size();

// Modifiers
void clear();
void insert(size_t pos,int element);
void insert(size_t pos,size_t count,int element);
void insert(size_t pos,initializer_list<int>ilist);
void erase(size_t pos);
void push_front(int element);
void pop_front();
void push_back(int element);
void pop_back();
void resize(size_t count);
void resize(size_t count,int element);
};
// Constructors
list::list()
{
this->faltu=0;
this->head=nullptr;
this->bottom=nullptr;
this->count=0;
}

list::list(size_t count,const int&value)
{
this->count=count;
list_node *t,*p;
for(int i=0;i<count;i++)
{
if(!this->head)
{
this->head=new list_node(value);
t=this->head;
}
else
{
p=t;
t->next=new list_node(value);
t->next->pre=p;
t=t->next;
}
this->bottom=t;
}
}

list::list(const list&other)
{
this->bottom=nullptr;
this->head=nullptr;
this->count=0;
this->faltu=0;
if(other.head)
{
this->count=other.count;
list_node *t,*j,*p;
j=other.head;
this->head=new list_node(*(j->element));
t=this->head;
while(j->next)
{
p=t;
t->next=new list_node(*(j->element));
t->next->pre=p;
t=t->next;
j=j->next;
}
this->bottom=t;
}
}

list::list(list&&other)
{
this->bottom=nullptr;
this->head=nullptr;
this->count=0;
this->faltu=0;
if(other.head)
{
this->bottom=other.bottom;
this->head=other.head;
this->count=other.count;
other.head=nullptr;
other.bottom=nullptr;
other.count=0;
}
}

list::list(initializer_list<int>ilist)
{
this->count=0;
this->bottom=nullptr;
this->head=nullptr;
this->faltu=0;
if(ilist.size()<=0)
{
this->count=0;
}
else
{
list_node *t,*p;
for(auto n:ilist)
{
if(!this->head)
{
this->head=new list_node(n);
t=this->head;
}
else
{
p=t;
t->next=new list_node(n);
t->next->pre=p;
t=t->next;
}
}
this->bottom=t;
this->count=ilist.size();
}
}
// Destructor
list::~list()
{
this->clear();
}

//Assignment Operators
list& list::operator=(const list&other)
{
if(!this->head && !other.head)return *this;
if(this->head==other.head)return *this;
if(!other.head)
{
this->head=nullptr;
this->bottom=nullptr;
this->count=0;
return *this;
}
list_node *t,*j,*p;
this->clear();
this->count=other.count;
j=other.head;
while(j)
{
if(!this->head)
{
this->head=new list_node(*(j->element));
t=this->head;
}
else
{
p=t;
t->next=new list_node(*(j->element));
t->next->pre=p;
t=t->next;
j=j->next;
}
}
this->bottom=t;
return *this;
}

list& list::operator=(list&&other)
{
if(!this->head && !other.head)return *this;
if(!other.head)
{
this->head=nullptr;
this->bottom=nullptr;
this->count=0;
return *this;
}
this->clear();
this->bottom=other.bottom;
this->head=other.head;
this->count=other.count;
other.head=nullptr;
other.count=0;
other.bottom=nullptr;
return *this;
}

list& list::operator=(initializer_list<int>ilist)
{
if(!this->head && ilist.size()<=0)return *this;
if(ilist.size()<=0)
{
this->head=nullptr;
this->bottom=nullptr;
this->count=0;
return *this;
}
this->clear();
this->bottom=nullptr;
this->head=nullptr;
this->count=ilist.size();
list_node *t,*p;
for(auto n:ilist)
{
if(!this->head)
{
this->head=new list_node(n);
t=this->head;
}
else
{
p=t;
t->next=new list_node(n);
t->next->pre=p;
t=t->next;
}
}
this->bottom=t;
return *this;
}

// Element Access
int& list::front()
{
if(!this->head)return this->faltu;
return *(this->head->element);
}

int& list::back()
{
if(!this->head)return this->faltu;
return *(this->bottom->element);
}
int& list::at(size_t pos)
{
if(!this->head)throw new invalid_argument("Empty list");
list_node *t;
t=this->head;
int x=0;
while(t && x<pos)
{
x++;
t=t->next;
}
return *t->element;
}

// Iterators
list::list_iterator list::begin()
{
return list_iterator(this->head,0);
}

list::list_iterator list::end()
{
return list_iterator(nullptr,this->count);
}

// Capacity
bool list::empty()
{
return this->count<=0;
}

size_t list::size()
{
return this->count;
}

size_t list::max_size()
{
return this->count;
}

// Modifiers
void list::clear()
{
if(!this->head)return;
list_node *t;
while(this->head)
{
t=this->head;
this->head=this->head->next;
delete []t;
}
this->bottom=nullptr;
this->head=nullptr;
this->count=0;
}

void list::insert(size_t pos,int element)
{
list_node *t,*j,*p;
if(!this->head)
{
this->bottom=this->head=new list_node(element);
++this->count;
return;
}
t=this->head;
int x=0;
while( t && x<pos)
{
x++;
j=t;
t=t->next;
}
++this->count;
p=new list_node(element);
if(!t)
{
j->next=p;
return;
}
if(t==this->head)
{
this->head->pre=p;
p->next=this->head;
this->head=p;
return;
}
if(t==this->bottom)
{
this->bottom->next=p;
p->pre=this->bottom;
this->bottom=p;
return;
}
p->pre=j;
j->next=p;
t->pre=p;
p->next=t;
}

void list::insert(size_t pos,size_t count,int element)
{
list_node *p,*p1,*p2,*t,*j,*tmp;
if(!this->head)
{
for(int i=0;i<count;++i)
{
if(!this->head)
{
this->head=new list_node(element);
t=this->head;
}
else
{
p=t;
t->next=new list_node(element);
t->next->pre=p;
t=t->next;
}
}
this->bottom=t;
this->count+=count;
return;
}
p1=this->head;
int x=0;
while( p1 && x<pos)
{
++x;
p2=p1;
p1=p1->next;
}
this->count+=count;
x=0;
t=nullptr;
while(x<count)
{
if(!t)
{
t=new list_node(element);
tmp=t;
}
else
{
p=t;
t->next=new list_node(element);
t->next->pre=p;
t=t->next;
++x;
}
}
if(!p1)
{
this->bottom=t;
p2->next=tmp;
tmp->pre=p2;
return;
}
if(p1==this->head)
{
this->head->pre=t;
t->next=this->head;
this->head=tmp;
return;
}
if(p1==this->bottom)
{
this->bottom->next=tmp;
tmp->pre=this->bottom;
this->bottom=t;
return;
}
}

void list::insert(size_t pos,initializer_list<int>ilist)
{
list_node *p,*p1,*p2,*t,*j,*tmp;
if(!this->head)
{
for(auto n:ilist)
{
if(!this->head){
this->head=new list_node(n);
t=this->head;
}
else
{
p=t;
t->next=new list_node(n);
t->next->pre=p;
t=t->next;
}
}
this->bottom=t;
this->count+=ilist.size();
return;
}
p1=this->head;
int x=0;
while(p1 && x<pos)
{
++x;
p2=p1;
p1=p1->next;
}
this->count+=ilist.size();
tmp=nullptr;
for(auto n:ilist)
{
if(!tmp)
{
tmp=new list_node(n);
t=tmp;
}
else
{
p=t;
t->next=new list_node(n);
t->next->pre=p;
t=t->next;
}
}
if(!p1)
{
p2->next=tmp;
this->bottom=t;
return;
}
if(p1==this->head)
{
this->head->pre=tmp;
t->next=this->head;
this->head=tmp;
return;
}
if(p1==this->bottom)
{
this->bottom->next=tmp;
tmp->pre=this->bottom;
this->bottom=t;
return;
}
tmp->pre=p2;
p2->next=tmp;
p1->pre=t;
t->next=p1;
}

void list::erase(size_t pos)
{
if(!this->head)return;
list_node *p,*p1,*p2,*t,*j;
p1=this->head;
int x=0;
while(p1 && x<pos)
{
++x;
p2=p1;
p1=p1->next;
}
if(!p1)
{
throw new out_of_range("nullptr");
}
if(p1==this->bottom)
{
this->bottom=this->bottom->pre;
this->bottom->next=nullptr;
delete p1;
--this->count;
return;
}
if(p1==this->head)
{
this->head->next->pre=nullptr;
this->head=this->head->next;
delete p1;
--this->count;
return;
}
p1->next->pre=p2;
p2->next=p1->next;
delete p1;
--this->count;
}

void list::push_front(int element)
{
list_node *p1,*p2;
if(!this->head)
{
this->bottom=this->head=new list_node(element);
++this->count;
}
else
{
p1=new list_node(element);
++this->count;
this->head->pre=p1;
p1->next=this->head;
this->head=p1;
}
}

void list::pop_front()
{
if(!this->head)return;
list_node *p1,*p2;
p1=this->head;
this->head=this->head->next;
this->head->pre=nullptr;
--this->count;
delete []p1;
}

void list::push_back(int element)
{
list_node *p1,*p2,*t;
if(!this->head)
{
this->bottom=this->head=new list_node(element);
++this->count;
return;
}
p2=new list_node(element);
p2->pre=this->bottom;
this->bottom->next=p2;
this->bottom=p2;
++this->count;
}

void list::pop_back()
{
if(!this->head)return;
list_node *p1,*p2,*t;
p1=this->bottom;
this->bottom=this->bottom->pre;
this->bottom=nullptr;
--this->count;
delete []p1;
}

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

list::list_node::list_node()
{
this->element=new int[1];
this->next=nullptr;
this->pre=nullptr;
}

list::list_node::list_node(int element)
{
this->element=new int[1];
*this->element=element;
this->next=nullptr;
this->pre=nullptr;
}

int main()
{
cout<<"==== Create List Object ===="<<endl;
list l1;
std::cout << "Initial size: " << l1.size() <<endl;
cout<<"Empty: "<<l1.empty()<<endl;
cout<<"Front: "<<l1.front()<<endl;
cout<<"Back: "<<l1.back()<<endl;
cout<<"-------------"<<endl;
cout<<"==== Push back ===="<<endl;
l1.push_back(10);
l1.push_back(20);
l1.push_back(30);
l1.push_back(40);
l1.push_back(50);
l1.push_back(60);
l1.push_back(70);
l1.push_back(80);
l1.push_back(90);
l1.push_back(100);
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
cout<<"Front: "<<l1.front()<<endl;
cout<<"Back: "<<l1.back()<<endl;
cout<<"at position: "<<l1.at(6)<<endl;
cout<<"------ iterator use -------"<<endl;
auto it=l1.begin();
auto ed=l1.end();
for(;it!=l1.end();++it)cout<<*it<<endl;
cout<<"------ for each loop ------"<<endl;
for(auto it:l1)cout<<it<<endl;
cout<<"== Erase at index front | back | 6 =="<<endl;
cout<<"Front: "<<l1.front()<<endl;
cout<<"Back: "<<l1.back()<<endl;
cout<<"at 6 position: "<<l1.at(6)<<endl;
l1.erase(9);
l1.erase(6);
l1.erase(0);
cout<<"Front: "<<l1.front()<<endl;
cout<<"Back: "<<l1.back()<<endl;
cout<<"at 6 position: "<<l1.at(6)<<endl;
for(auto it:l1)cout<<it<<endl;
cout<<"----------------------"<<endl;
cout<<"=== create object : count 5 | element 10 ==="<<endl;
list l2(5,10);
for(auto it:l2)cout<<it<<endl;
cout<<"-----------------"<<endl;
cout<<"=== Copy Constructor ==="<<endl;
list l3(l2);
cout<<"Front: "<<l3.front()<<endl;
cout<<"Back: "<<l3.back()<<endl;
cout<<"Size: "<<l3.size()<<endl;
for(auto it:l3)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Move Constructor ==="<<endl;
list l4(move(l2));
cout<<"Front: "<<l4.front()<<endl;
cout<<"Back: "<<l4.back()<<endl;
cout<<"Size: "<<l4.size()<<endl;
for(auto it:l4)cout<<it<<endl;
cout<<"=== Paramererized(Initializer)Constructor ==="<<endl;
list l8=initializer_list<int>{100,200,300,400};
cout<<"Front: "<<l8.front()<<endl;
cout<<"Back: "<<l8.back()<<endl;
cout<<"Size: "<<l8.size()<<endl;
for(auto it:l8)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Copy Assignment ==="<<endl;
list l5;
l5=l1;
cout<<"Front: "<<l5.front()<<endl;
cout<<"Back: "<<l5.back()<<endl;
cout<<"Size: "<<l5.size()<<endl;
for(auto it:l5)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Move Assignment ==="<<endl;
list l6;
l6=move(l3);
cout<<"Front: "<<l6.front()<<endl;
cout<<"Back: "<<l6.back()<<endl;
cout<<"Size: "<<l6.size()<<endl;
for(auto it:l6)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Initializer Assignment ==="<<endl;
list l7;
l7=initializer_list<int>{100,200,300,400};
cout<<"Front: "<<l7.front()<<endl;
cout<<"Back: "<<l7.back()<<endl;
cout<<"Size: "<<l7.size()<<endl;
for(auto it:l7)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Insert ==="<<endl;
list l9;
l9.insert(0,10000);
l9.insert(1,1000);
l9.insert(2,5,2000);
l9.insert(7,3000);
l9.insert(8,30000);
cout<<"Front: "<<l9.front()<<endl;
cout<<"Back: "<<l9.back()<<endl;
cout<<"Size: "<<l9.size()<<endl;
for(auto it:l9)cout<<it<<endl;
cout<<"------------"<<endl;
list l10;
l10.push_back(20);
l10.push_back(10);
l10.insert(0,{1,2,3,4,5,6,7});
cout<<"Front: "<<l10.front()<<endl;
cout<<"Back: "<<l10.back()<<endl;
cout<<"Size: "<<l10.size()<<endl;
for(auto it:l10)cout<<it<<endl;
cout<<"------------"<<endl;

return 0;
}
 
