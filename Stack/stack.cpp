#include<iostream>
#include<cstdint>
#include<cstring>
using namespace std;

class stk
{
int *ptr;
size_t sz;
size_t cp;
public:
stk();
stk(size_t cp);
stk(const stk&other);
stk(stk&&other);
~stk();
stk& operator=(const stk&other);
stk& operator=(stk&&other);
void push(int data);
void pop();
int top();
bool empty();
size_t size();
size_t capacity();
void clear();
void reserve(size_t cp);
};

stk::stk()
{
this->sz=0;
this->cp=0;
this->ptr=nullptr;
}
stk::stk(size_t cp)
{
this->cp=cp;
this->sz=0;
this->ptr=new int[this->cp];
}
stk::stk(const stk&other)
{
this->sz=0;
this->cp=0;
this->ptr=nullptr;
if(other.ptr)
{
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new int[this->cp];
}
}
stk::stk(stk&&other)
{
this->sz=0;
this->cp=0;
this->ptr=nullptr;
if(other.ptr)
{
this->sz=other.sz;
this->cp=other.cp;
this->ptr=other.ptr;
other.sz=0;
other.cp=0;
other.ptr=nullptr;
}
}
stk::~stk()
{
delete []this->ptr;
}
stk& stk::operator=(const stk&other)
{
if(this->ptr==other.ptr)return *this;
if(!this->ptr && !other.ptr)return *this;
if(!this->ptr)
{
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new int[this->cp];
memcpy(this->ptr,other.ptr,sizeof(int)*this->sz);
return *this;
}
if(!other.ptr)
{
this->sz=0;
this->ptr=nullptr;
return *this;
}
if(this->cp<other.cp)
{
delete []this->ptr;
this->cp=other.cp;
this->ptr=new int[this->cp];
}
this->sz=other.sz;
memcpy(this->ptr,other.ptr,sizeof(int)*this->sz);
return *this;
}

stk& stk::operator=(stk&&other)
{
if(this->ptr==other.ptr)return *this;
if(!this->ptr && !other.ptr)return *this;
if(!this->ptr)
{
this->ptr=other.ptr;
this->sz=other.sz;
this->cp=other.cp;
other.ptr=nullptr;
other.sz=0;
return *this;
}
if(!other.ptr)
{
this->ptr=nullptr;
this->sz=0;
return *this;
}
if(this->cp < other.cp)
{
delete []this->ptr;
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new int[this->cp];
memcpy(this->ptr,other.ptr,sizeof(int)*this->sz);
other.ptr=nullptr;
other.sz=0;
}
else
{
this->sz=other.sz;
memcpy(this->ptr,other.ptr,sizeof(int)*this->sz);
delete []other.ptr;
other.ptr=nullptr;
other.sz=0;
}
return *this;
}
void stk::push(int data)
{
if(this->cp==0)
{
this->cp=1;
this->ptr=new int[this->cp];
this->ptr[0]=data;
this->sz=1;
return;
}
if(this->sz==this->cp)
{
int *tmp;
this->cp=this->cp+1;
tmp=new int[this->cp];
memcpy(tmp,this->ptr,sizeof(int)*this->sz);
delete []this->ptr;
this->ptr=tmp;
this->ptr[this->sz]=data;
++(this->sz);
return;
}
this->ptr[this->sz]=data;
++(this->sz);
}
void stk::pop()
{
if(this->sz>0)--(this->sz);
}
int stk::top()
{
return this->ptr[this->sz-1];
}
bool stk::empty()
{
return this->sz==0;
}
size_t stk::size()
{
return this->sz;
}
size_t stk::capacity()
{
return this->cp;
}
void stk::clear()
{
while(!this->empty())this->pop();
}
void stk::reserve(size_t cp)
{
this->cp=cp;
this->ptr=new int[this->cp];
}

int main()
{
stk s1;
cout<<"==== Create S1 stack object ===="<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
cout<<"Empty s1: "<<s1.empty()<<endl;
cout<<"==========="<<endl;
cout<<"==== Push ===="<<endl;
s1.push(10);
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
s1.push(20);
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
s1.push(30);
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
s1.push(40);
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
s1.push(50);
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
s1.push(60);
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
cout<<"==== Pop ===="<<endl;
s1.pop();
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
s1.pop();
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
s1.pop();
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
s1.clear();
cout<<"Top s1: "<<s1.top()<<endl;
cout<<"Size s1: "<<s1.size()<<endl;
cout<<"Capacity s1: "<<s1.capacity()<<endl;
cout<<"======================"<<endl;
stk s2(10);
cout<<"==== Create S2 stack object ===="<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
cout<<"Empty s2: "<<s2.empty()<<endl;
cout<<"==========="<<endl;
cout<<"==== Push ===="<<endl;
s2.push(10);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push(20);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push(30);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push(40);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push(50);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;s2.push(40);
s2.push(60);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;s2.push(40);
s2.push(70);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;s2.push(40);
s2.push(80);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push(90);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push(100);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push(110);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push(120);
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
cout<<"===================="<<endl;
stk s3(s2);
cout<<"==== COPY S2 ==> S3 stack object ===="<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
cout<<"Empty s2: "<<s2.empty()<<endl;
cout<<"==== Create S3 stack object ===="<<endl;
cout<<"Size s3: "<<s3.size()<<endl;
cout<<"Capacity s3: "<<s3.capacity()<<endl;
cout<<"Empty s3: "<<s3.empty()<<endl;
cout<<"==========="<<endl;
stk s4(move(s2));
cout<<"==== MOVE S2 ==> S4 stack object ===="<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
cout<<"Empty s2: "<<s2.empty()<<endl;
cout<<"==== Create S4 stack object ===="<<endl;
cout<<"Size s4: "<<s4.size()<<endl;
cout<<"Capacity s4: "<<s4.capacity()<<endl;
cout<<"Empty s4: "<<s4.empty()<<endl;
cout<<"==========="<<endl;
stk s5;
s5=s3;
cout<<"==== COPY Assignmenet S3 ==> S5 stack object ===="<<endl;
cout<<"Size s3: "<<s3.size()<<endl;
cout<<"Capacity s3: "<<s3.capacity()<<endl;
cout<<"Empty s3: "<<s3.empty()<<endl;
cout<<"==== Create S5 stack object ===="<<endl;
cout<<"Size s5: "<<s5.size()<<endl;
cout<<"Capacity s5: "<<s5.capacity()<<endl;
cout<<"Empty s5: "<<s5.empty()<<endl;
cout<<"============="<<endl;
stk s6;
s6=move(s3);
cout<<"==== Move Assignmenet S3 ==> S6 stack object ===="<<endl;
cout<<"Size s3: "<<s3.size()<<endl;
cout<<"Capacity s3: "<<s3.capacity()<<endl;
cout<<"Empty s3: "<<s3.empty()<<endl;
cout<<"==== Create S6 stack object ===="<<endl;
cout<<"Size s6: "<<s6.size()<<endl;
cout<<"Capacity s6: "<<s6.capacity()<<endl;
cout<<"Empty s6: "<<s6.empty()<<endl;
cout<<"============="<<endl;

return 0;
}

