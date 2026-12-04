#include<iostream>
#include<cstdint>
using namespace std;
class forward_list
{
class forward_list_node
{
int data;
forward_list_node *next;
public :
forward_list_node(int data);
friend class forward_list;
friend class iterator;
};
forward_list_node *head;
void _clear(forward_list_node *head);
void copy_list(forward_list_node *head);
size_t sz;
public :
class iterator
{
forward_list_node *f_ptr;
public :
iterator(forward_list_node *head);
bool operator!=(iterator other);
bool operator==(iterator other);
void operator++();
void operator++(int);
int& operator*();
int* operator->();
friend class forward_list;
friend class forward_list_node;
};
forward_list();
forward_list(const forward_list &other);
forward_list(forward_list &&other);
~forward_list();
forward_list& operator=(const forward_list &other);
forward_list& operator=(forward_list &&other);
void push_front(int data);
void pop_front();
void insert_after(int pos,int data);
void erase_after(int pos);
bool empty();
size_t max_size();
int front();
void merge(forward_list_node *head);
void swap(forward_list_node *head);
iterator begin();
iterator end();
void clear();
void print_list();
};
forward_list::forward_list_node::forward_list_node(int data)
{
this->data=data;
this->next=nullptr;
}
int& forward_list::iterator::operator*()
{
return this->f_ptr->data;
}
int* forward_list::iterator::operator->()
{
return &(this->f_ptr->data); 
}
void forward_list::iterator::operator++()
{
this->f_ptr=this->f_ptr->next;
}
void forward_list::iterator::operator++(int)
{
this->f_ptr=this->f_ptr->next;
}
bool forward_list::iterator::operator!=(iterator other)
{
return this->f_ptr!=other.f_ptr;
}
bool forward_list::iterator::operator==(iterator other)
{
return this->f_ptr==other.f_ptr;
}
forward_list::forward_list()
{
this->head=nullptr;
this->sz=0;
}
forward_list::forward_list(const forward_list &other)
{
this->head=nullptr;
this->sz=0;
if(other.head)
{
this->copy_list(other.head);
this->sz=other.sz;
}
}
forward_list::forward_list(forward_list &&other)
{
this->head=other.head;
this->sz=other.sz;
other.head=nullptr;
other.sz=0;
}
forward_list::~forward_list()
{
this->clear();
}
forward_list& forward_list::operator=(const forward_list &other)
{
if(!this->head && !other.head)return *this;
this->clear();
this->copy_list(other.head);
this->sz=other.sz;
return *this;
}
forward_list& forward_list::operator=(forward_list &&other)
{
this->clear();
this->head=other.head;
this->sz=other.sz;
other.sz=0;
other.head=nullptr;
return *this;
}
void forward_list::copy_list(forward_list_node *head)
{
if(!head)
{
this->head=nullptr;
return;
}
forward_list_node *ot,*ct;
this->head=new forward_list_node(head->data);
ct=this->head;
ot=head;
while(ot)
{
ct->next=new forward_list_node(ot->next->data);
ot=ot->next;
}
}

void forward_list::_clear(forward_list_node *head)
{
if(!head)return;
forward_list_node *t,*j;
t=head;
while(t)
{
j=t;
t=t->next;
delete j;
}
}

void forward_list::clear()
{
this->_clear(this->head);
this->head=nullptr;
this->sz=0;
}

void forward_list::push_front(int data)
{
forward_list_node *t,*j;
t=new forward_list_node(data);
++this->sz;
if(!this->head)
{
this->head=t;
}
else
{
t->next=this->head;
this->head=t;
}
}

void forward_list::pop_front()
{
if(!this->head)return;
forward_list_node *t;
t=this->head;
this->head=this->head->next;
--this->sz;
delete t;
}

void forward_list::insert_after(int pos,int data)
{
if(!this->head || pos<0)return;
forward_list_node *t,*j,*p;
t=this->head;
int x=0;
while(t && x<pos)
{
j=t;
t=t->next;
++x;
}
p=new forward_list_node(data);
++this->sz;
if(t==this->head)
{
this->head=p;
return;
}
if(!t)
{
j->next=p;
return;
}
p->next=t;
j->next=p;
}

void forward_list::erase_after(int pos)
{
if(!this->head || pos<0)return;
forward_list_node *p1,*p2;
p1=this->head;
int x=0;
while(p1 && x<pos)
{
p2=p1;
p1=p1->next;
++x;
}
if(!p1)
{
return;
}
if(p1==this->head)
{
this->head=p1->next;
--this->sz;
delete p1;
return;
}
p2->next=p1->next;
--this->sz;
delete p1;
}

bool forward_list::empty()
{
return this->sz==0;
}

size_t forward_list::max_size()
{
return this->sz;
}

int forward_list::front()
{
return this->head->data;
}

void forward_list::merge(forward_list_node *head)
{
if(!this->head)
{
this->head=head;
return;
}
if(!head)return;
forward_list_node *t,*j;
}

void forward_list::swap(forward_list_node *head)
{

}

forward_list::iterator::iterator(forward_list_node *head)
{
this->f_ptr=head;
}

forward_list::iterator forward_list::begin()
{
iterator iter(this->head);
return iter;
}
forward_list::iterator forward_list::end()
{
iterator iter(nullptr);
return iter;
}

void forward_list::print_list()
{
if(!this->head)return;
forward_list_node *t;
t=this->head;
while(t)
{
cout<<t->data<<endl;
t=t->next;
}
}

int main()
{
forward_list f;
cout<<"==== Initially ===="<<endl;
cout<<"Size: "<<f.max_size()<<endl;
cout<<"Empty: "<<f.empty()<<endl;
cout<<"==== Push front ===="<<endl;
f.push_front(10);
f.push_front(20);
f.push_front(30);
f.push_front(40);
f.push_front(50);
f.push_front(60);
f.push_front(70);
f.push_front(80);
f.push_front(90);
f.push_front(100);
f.push_front(110);
cout<<"==== Print List ===="<<endl;
cout<<"Size: "<<f.max_size()<<endl;
cout<<"Empty: "<<f.empty()<<endl;
f.print_list();
cout<<"-------------------"<<endl;
cout<<"==== Pop front ===="<<endl;
f.pop_front();
cout<<"Size: "<<f.max_size()<<endl;
f.print_list();
cout<<"-------------------"<<endl;
f.pop_front();
cout<<"Size: "<<f.max_size()<<endl;
f.print_list();
cout<<"-------------------"<<endl;
cout<<"==== Insert after pos ==="<<endl;
f.insert_after(2,1000);
cout<<"==== Print List ===="<<endl;
cout<<"Size: "<<f.max_size()<<endl;
cout<<"Empty: "<<f.empty()<<endl;
f.print_list();
cout<<"-------------------"<<endl;
cout<<"==== Insert after pos ==="<<endl;
f.insert_after(-1,2000);
cout<<"==== Print List ===="<<endl;
cout<<"Size: "<<f.max_size()<<endl;
cout<<"Empty: "<<f.empty()<<endl;
f.print_list();
cout<<"-------------------"<<endl;
cout<<"==== Insert after pos ==="<<endl;
f.insert_after(222,3900);
cout<<"==== Print List ===="<<endl;
cout<<"Size: "<<f.max_size()<<endl;
cout<<"Empty: "<<f.empty()<<endl;
f.print_list();
cout<<"-------------------"<<endl;
cout<<"==== Erase after pos ==="<<endl;
cout<<"after"<<endl;
f.print_list();
cout<<"-----------------"<<endl;
f.erase_after(2);
f.print_list();
cout<<"-------------------"<<endl;
cout<<"POS: 0"<<endl;
f.erase_after(0);
f.print_list();
cout<<"-------------------"<<endl;
cout<<"POS: -1"<<endl;
f.erase_after(-1);
f.print_list();
cout<<"-------------------"<<endl;
cout<<"POS: 333"<<endl;
f.erase_after(333);
f.print_list();
cout<<"-------------------"<<endl;
cout<<"==== Print List ===="<<endl;
cout<<"Size: "<<f.max_size()<<endl;
cout<<"Empty: "<<f.empty()<<endl;
f.print_list();
cout<<"-------------------"<<endl;
forward_list f1(f);
cout<<"==== Copy Constructor ===="<<endl;
cout<<"Size: "<<f1.max_size()<<endl;
cout<<"Empty: "<<f1.empty()<<endl;
f1.print_list();
cout<<"-------------------"<<endl;
forward_list f2(move(f));
cout<<"==== Move Constructor ===="<<endl;
cout<<"Size: "<<f2.max_size()<<endl;
cout<<"Empty: "<<f2.empty()<<endl;
f2.print_list();
cout<<"-------------------"<<endl;
forward_list f3;
f3=f1;
cout<<"==== Copy Assignment ===="<<endl;
cout<<"Size: "<<f3.max_size()<<endl;
cout<<"Empty: "<<f3.empty()<<endl;
f3.print_list();
cout<<"-------------------"<<endl;
forward_list f4;
f4=move(f1);
cout<<"==== Move assignment ===="<<endl;
cout<<"Size: "<<f4.max_size()<<endl;
cout<<"Empty: "<<f4.empty()<<endl;
f4.print_list();
cout<<"-------------------"<<endl;
return 0;
}
