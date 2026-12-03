#include<initializer_list>
#include<iostream>
#include<cstdint>
using namespace std;
template<typename T>
class list
{
private :
class list_node
{
private :
T *element;
list_node *pre;
list_node *next;
public:
list_node();
list_node(T element);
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
T& operator*();
T& operator->();

// Increament/Decreament operators
void operator++();
void operator++(int);
// Compare Operators
bool operator==(const list_iterator&other) const;
bool operator!=(const list_iterator&other) const;
friend class list;
};
T faltu;
size_t count;
list_node *head;
list_node *bottom;
public :
// Constructors 
list();
list(size_t count,const T&value);
list(const list&other);
list(list&&other);
list(initializer_list<T>ilist);

// Destructor
~list();

//Assignment Operators
list& operator=(const list&other);
list& operator=(list&&other);
list& operator=(initializer_list<T>ilist);

// Element Access
T& front();
T& back();
T& at(size_t pos);

// Iterators
list_iterator begin();
list_iterator end();

// Capacity
bool empty();
size_t size();
size_t max_size();

// Modifiers
void clear();
void insert(size_t pos,T element);
void insert(size_t pos,size_t count,T element);
void insert(size_t pos,initializer_list<T>ilist);
void erase(size_t pos);
void push_front(T element);
void pop_front();
void push_back(T element);
void pop_back();
void resize(size_t count);
void resize(size_t count,T element);
};

// Constructors
template<typename T>
list<T>::list()
{
this->faltu=T{};
this->head=nullptr;
this->bottom=nullptr;
this->count=0;
}

template<typename T>
list<T>::list(size_t count,const T&value)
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

template<typename T>
list<T>::list(const list<T>&other)
{
this->bottom=nullptr;
this->head=nullptr;
this->count=0;
this->faltu=T{};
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

template<typename T>
list<T>::list(list<T>&&other)
{
this->bottom=nullptr;
this->head=nullptr;
this->count=0;
this->faltu=T{};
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

template<typename T>
list<T>::list(initializer_list<T>ilist)
{
this->count=0;
this->bottom=nullptr;
this->head=nullptr;
this->faltu=T{};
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
template<typename T>
list<T>::~list()
{
this->clear();
}

//Assignment Operators
template<typename T>
list<T>& list<T>::operator=(const list<T>&other)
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

template<typename T>
list<T>& list<T>::operator=(list<T>&&other)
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

template<typename T>
list<T>& list<T>::operator=(initializer_list<T>ilist)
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
template<typename T>
T& list<T>::front()
{
if(!this->head)return this->faltu; 
return *(this->head->element);
}

template<typename T>
T& list<T>::back()
{
if(!this->head)return this->faltu;
return *(this->bottom->element);
}

template<typename T>
T& list<T>::at(size_t pos)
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
template<typename T>
typename list<T>::list_iterator list<T>::begin()
{
return list_iterator(this->head,0);
}

template<typename T>
typename list<T>::list_iterator list<T>::end()
{
return list_iterator(nullptr,this->count);
}

// Capacity
template<typename T>
bool list<T>::empty()
{
return this->count<=0;
}

template<typename T>
size_t list<T>::size()
{
return this->count;
}

template<typename T>
size_t list<T>::max_size()
{
return this->count;
}

// Modifiers
template<typename T>
void list<T>::clear()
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

template<typename T>
void list<T>::insert(size_t pos,T element)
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

template<typename T>
void list<T>::insert(size_t pos,size_t count,T element)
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
tmp->pre=p2;
p2->next=tmp;
p1->pre=t;
t->next=p1;
}

template<typename T>
void list<T>::insert(size_t pos,initializer_list<T>ilist)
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

template<typename T>
void list<T>::erase(size_t pos)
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

template<typename T>
void list<T>::push_front(T element)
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

template<typename T>
void list<T>::pop_front()
{
if(!this->head)return;
list_node *p1,*p2;
p1=this->head;
this->head=this->head->next;
this->head->pre=nullptr;
--this->count;
delete []p1;
}

template<typename T>
void list<T>::push_back(T element)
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

template<typename T>
void list<T>::pop_back()
{
if(!this->head)return;
list_node *p1,*p2,*t;
p1=this->bottom;
this->bottom=this->bottom->pre;
this->bottom=nullptr;
--this->count;
delete []p1;
}


template<typename T>
list<T>::list_node::list_node()
{
this->element=new T[1];
this->next=nullptr;
this->pre=nullptr;
}

template<typename T>
list<T>::list_node::list_node(T element)
{
this->element=new T[1];
*this->element=element;
this->next=nullptr;
this->pre=nullptr;
}
    
template<typename T>
list<T>::list_iterator::list_iterator(list_node *_list,size_t index)
{
this->_list=_list;
this->index=index;
}

// Access operators
template<typename T>
T& list<T>::list_iterator::operator*()
{
return *(this->_list->element);
}

template<typename T>
T& list<T>::list_iterator::operator->()
{
return *(this->_list->element);
}

// Increament/Decreament operators
template<typename T>
void list<T>::list_iterator::operator++()
{
if(this->_list)
{
++this->index;
this->_list=this->_list->next;
}
}
template<typename T>
void list<T>::list_iterator::operator++(int)
{
if(this->_list)
{
this->index++;
this->_list=this->_list->next;
}
}
// Compare Operators
template<typename T>
bool list<T>::list_iterator::operator==(const list<T>::list_iterator&other) const
{
return this->index==other.index;
}

template<typename T>
bool list<T>::list_iterator::operator!=(const list<T>::list_iterator&other) const
{
return this->index!=other.index;
}

int main()
{
cout<<"==== Create List Object ===="<<endl;
list<int> l1;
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
list<int> l2(5,10);
for(auto it:l2)cout<<it<<endl;
cout<<"-----------------"<<endl;
cout<<"=== Copy Constructor ==="<<endl;
list<int> l3(l1);
cout<<"Front: "<<l3.front()<<endl;
cout<<"Back: "<<l3.back()<<endl;
cout<<"Size: "<<l3.size()<<endl;
for(auto it:l3)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Move Constructor ==="<<endl;
list<int> l4(move(l1));
cout<<"Front: "<<l4.front()<<endl;
cout<<"Back: "<<l4.back()<<endl;
cout<<"Size: "<<l4.size()<<endl;
for(auto it:l4)cout<<it<<endl;
cout<<"=== Paramererized(Initializer)Constructor ==="<<endl;
list<char> l8=initializer_list<char>{'A','B','C','D'};
cout<<"Front: "<<l8.front()<<endl;
cout<<"Back: "<<l8.back()<<endl;
cout<<"Size: "<<l8.size()<<endl;
for(auto it:l8)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Copy Assignment ==="<<endl;
list<char> l5;
l5=l8;
cout<<"Front: "<<l5.front()<<endl;
cout<<"Back: "<<l5.back()<<endl;
cout<<"Size: "<<l5.size()<<endl;
for(auto it:l5)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Move Assignment ==="<<endl;
list<char> l6;
l6=move(l8);
cout<<"Front: "<<l6.front()<<endl;
cout<<"Back: "<<l6.back()<<endl;
cout<<"Size: "<<l6.size()<<endl;
for(auto it:l6)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Initializer Assignment ==="<<endl;
list<string> l7;
l7=initializer_list<string>{"Good","Bad","Sad","Ungly"};
cout<<"Front: "<<l7.front()<<endl;
cout<<"Back: "<<l7.back()<<endl;
cout<<"Size: "<<l7.size()<<endl;
for(auto it:l7)cout<<it<<endl;
cout<<"---------------------"<<endl;
cout<<"=== Insert ==="<<endl;
list<float> l9;
l9.insert(0,100.500f);
l9.insert(1,10.500f);
l9.insert(2,5,20.500f);
l9.insert(7,30.500f);
l9.insert(8,300.400f);
cout<<"Front: "<<l9.front()<<endl;
cout<<"Back: "<<l9.back()<<endl;
cout<<"Size: "<<l9.size()<<endl;
for(auto it:l9)cout<<it<<endl;
cout<<"------------"<<endl;
list<double> l10;
l10.push_back(20.3);
l10.push_back(10.4);
l10.insert(0,{1.7,2.2,3.8,4.4,5.2,6.8,7.3});
cout<<"Front: "<<l10.front()<<endl;
cout<<"Back: "<<l10.back()<<endl;
cout<<"Size: "<<l10.size()<<endl;
for(auto it:l10)cout<<it<<endl;
cout<<"------------"<<endl;
return 0;
}
