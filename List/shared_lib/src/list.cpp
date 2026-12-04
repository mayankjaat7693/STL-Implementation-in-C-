#include<mylist.h>
#include<list_node.h>
#include<list_iterator.h>

// Constructors
list::list()
{
this->head=nullptr;
this->count=0;
this->faltu=0;
}

list::list(size_t count,const int&value)
{
this->faltu;
this->count=count;
list_node *t;
t=new list_node(value);
this->head=t;
for(int i=1;i<count;i++)
{
t->next=new list_node(value);
t=t->next;
}
}

list::list(const list&other)
{
this->faltu=0;
this->head=nullptr;
this->count=0;
if(other.head)
{
this->count=other.count;
list_node *t,*j;
j=other.head;
this->head=new list_node(*(j->element));
t=this->head;
while(j->next)
{
t->next=new list_node(*(j->element));
t=t->next;
j=j->next;
}
}
}

list::list(list&&other)
{
this->faltu=0;
this->head=nullptr;
this->count=0;
if(other.head)
{
this->head=other.head;
this->count=other.count;
other.head=nullptr;
other.count=0;
}
}

list::list(initializer_list<int>ilist)
{
this->count=0;
this->faltu=0;
this->head=nullptr;
if(ilist.size()<=0)
{
this->count=0;
}
else
{
list_node *t;
for(auto n:ilist)
{
if(!this->head)
{
this->head=new list_node(n);
t=this->head;
}
t->next=new list_node(n);
t=t->next;
}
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
this->count=0;
return *this;
}
if(!this->head)
{
this->count=other.count;
list_node *t,*j;
j=other.head;
this->head=new list_node(*(j->element));
t=this->head;
while(j)
{
t->next=new list_node(*(j->element));
t=t->next;
j=j->next;
}
return *this;
}
if(this->count<other.count)
{
delete []this->head;
this->count=count;
list_node *t,*j;
j=other.head;
t=new list_node(*(j->element));
this->head=t;
while(j)
{
t->next=new list_node(*(j->element));
t=t->next;
j=j->next;
}
}
else
{
this->count=other.count;
this->head=nullptr;
list_node *t,*j;
j=other.head;
this->head=new list_node(*(j->element));
t=this->head;
while(j)
{
t->next=new list_node(*(j->element));
t=t->next;
j=j->next;
}
}
return *this;
}

list& list::operator=(list&&other)
{
if(!this->head && !other.head)return *this;
if(!other.head)
{
this->head=nullptr;
this->count=0;
return *this;
}
if(!this->head)
{
this->head=other.head;
this->count=other.count;
other.head=nullptr;
other.count=0;
return *this;
}
delete []this->head;
this->count=other.count;
this->head=other.head;
other.head=nullptr;
other.count=0;
return *this;
}
list& list::operator=(initializer_list<int>ilist)
{
if(!this->head && ilist.size()<=0)return *this;

if(ilist.size()<=0)
{
this->head=nullptr;
this->count=0;
return *this;
}
if(!this->head)
{
list_node *t;
for(auto n:ilist)
{
if(!this->head)
{
this->head=new list_node(n);
t=this->head;
}
t->next=new list_node(n);
t=t->next;
}
this->count=ilist.size();
return *this;
}
delete []this->head;
this->head=nullptr;
this->count=ilist.size();
list_node *t;
for(auto n:ilist)
{
if(!this->head)
{
this->head=new list_node(n);
t=this->head;
}
t->next=new list_node(n);
t=t->next;
}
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
list_node *t;
t=this->head;
while(t->next)
{
t=t->next;
}
return *(t->element);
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
list_iterator list::begin()
{
return list_iterator(this->head,0);
}

list_iterator list::end()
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
this->head=nullptr;
this->count=0;
}

void list::insert(size_t pos,int element)
{
list_node *t,*j,*p;
if(!this->head)
{
this->head=new list_node(element);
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
p->next=this->head;
this->head=p;
return;
}
j->next=p;
p->next=t;
}

void list::insert(size_t pos,size_t count,int element)
{
list_node *p1,*p2,*t,*j,*tmp;
if(!this->head)
{
for(int i=0;i<count;++i)
{
if(!this->head)
{
this->head=new list_node(element);
t=this->head;
}
t->next=new list_node(element);
t=t->next;
}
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
t=new list_node(element);
tmp=t;
x=1;
while(x<count)
{
t->next=new list_node(element);
t=t->next;
++x;
}
t=t->next;
if(!p1)
{
p2->next=tmp;
return;
}
if(p1==this->head)
{
t->next=this->head;
this->head=tmp;
return;
}
p2->next=tmp;
t->next=p1;
}
void list::insert(size_t pos,initializer_list<int>ilist)
{
list_node *p1,*p2,*t,*j,*tmp;
if(!this->head)
{
for(auto n:ilist)
{
if(!this->head){
this->head=new list_node(n);
t=this->head;
}
t->next=new list_node(n);
t=t->next;
}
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
t->next=new list_node(n);
t=t->next;
}
}
if(!p1)
{
p2->next=tmp;
return;
}
if(p1==this->head)
{
t->next=this->head;
this->head=tmp;
return;
}
p2->next=tmp;
t->next=p1;
}

void list::erase(size_t pos)
{
if(!this->head)return;
list_node *p1,*p2,*t,*j;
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
if(p1==this->head)
{
this->head=this->head->next;
delete p1;
--this->count;
return;
}
p2->next=p1->next;
delete p1;
--this->count;
}

void list::push_front(int element)
{
list_node *p1,*p2;
if(!this->head)
{
this->head=new list_node(element);
++this->count;
}
else
{
p1=new list_node(element);
++this->count;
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
--this->count;
delete []p1;
}

void list::push_back(int element)
{
list_node *p1,*p2,*t;
if(!this->head)
{
this->head=new list_node(element);
}
else
{
p1=this->head;
while(p1->next)
{
p1=p1->next;
}
p2=new list_node(element);
p1->next=p2;
}
++this->count;
}

void list::pop_back()
{
if(!this->head)return;
list_node *p1,*p2,*t;
p1=this->head;
while(p1->next)
{
p2=p1;
p1=p1->next;
}
--this->count;
p2->next=nullptr; 
delete []p1;
}


