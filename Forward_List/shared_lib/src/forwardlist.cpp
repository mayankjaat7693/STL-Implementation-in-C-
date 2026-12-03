#include<myforwardlist.h>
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

