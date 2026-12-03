#include<iostream>
#include<string>
#include<cstdint>
#include<cstring>
using namespace std;

template<typename T>
class stk
{
T *ptr;
size_t sz;
size_t cp;
public:
stk();
stk(size_t cp);
stk(const stk<T>&other);
stk(stk<T>&&other);
~stk();
stk& operator=(const stk<T>&other);
stk& operator=(stk<T>&&other);
void push(T data);
void pop();
T top();
bool empty();
size_t size();
size_t capacity();
void clear();
void reserve(size_t cp);
};

template<typename T>
stk<T>::stk()
{
this->sz=0;
this->cp=0;
this->ptr=nullptr;
}
template<typename T>
stk<T>::stk(size_t cp)
{
this->cp=cp;
this->sz=0;
this->ptr=new T[this->cp];
}
template<typename T>
stk<T>::stk(const stk<T>&other)
{
this->sz=0;
this->cp=0;
this->ptr=nullptr;
if(other.ptr)
{
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new T[this->cp];
}
}
template<typename T>
stk<T>::stk(stk<T>&&other)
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
template<typename T>
stk<T>::~stk()
{
delete []this->ptr;
}
template<typename T>
stk<T>& stk<T>::operator=(const stk<T>&other)
{
if(this->ptr==other.ptr)return *this;
if(!this->ptr && !other.ptr)return *this;
if(!this->ptr)
{
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new T[this->cp];
memcpy(this->ptr,other.ptr,sizeof(T)*this->sz);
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
this->ptr=new T[this->cp];
}
this->sz=other.sz;
memcpy(this->ptr,other.ptr,sizeof(T)*this->sz);
return *this;
}

template<typename T>
stk<T>& stk<T>::operator=(stk<T>&&other)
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
this->ptr=new T[this->cp];
memcpy(this->ptr,other.ptr,sizeof(T)*this->sz);
other.ptr=nullptr;
other.sz=0;
}
else
{
this->sz=other.sz;
memcpy(this->ptr,other.ptr,sizeof(T)*this->sz);
delete []other.ptr;
other.ptr=nullptr;
other.sz=0;
}
return *this;
}
template<typename T>
void stk<T>::push(T data)
{
if(this->cp==0)
{
this->cp=1;
this->ptr=new T[this->cp];
this->ptr[0]=data;
this->sz=1;
return;
}
if(this->sz==this->cp)
{
T *tmp;
this->cp=this->cp+1;
tmp=new T[this->cp];
memcpy(tmp,this->ptr,sizeof(T)*this->sz);
delete []this->ptr;
this->ptr=tmp;
this->ptr[this->sz]=data;
++(this->sz);
return;
}
this->ptr[this->sz]=data;
++(this->sz);
}
template<typename T>
void stk<T>::pop()
{
if(this->sz>0)--(this->sz);
}
template<typename T>
T stk<T>::top()
{
return this->ptr[this->sz-1];
}
template<typename T>
bool stk<T>::empty()
{
return this->sz==0;
}
template<typename T>
size_t stk<T>::size()
{
return this->sz;
}
template<typename T>
size_t stk<T>::capacity()
{
return this->cp;
}
template<typename T>
void stk<T>::clear()
{
while(!this->empty())this->pop();
}
template<typename T>
void stk<T>::reserve(size_t cp)
{
this->cp=cp;
this->ptr=new T[this->cp];
}

int main()
{
stk <int>s1;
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
stk <char>s2(10);
cout<<"==== Create S2 stack object ===="<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
cout<<"Empty s2: "<<s2.empty()<<endl;
cout<<"==========="<<endl;
cout<<"==== Push ===="<<endl;
s2.push('A');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push('B');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push('C');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push('D');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push('E');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;s2.push(40);
s2.push('F');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;s2.push(40);
s2.push('G');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;s2.push(40);
s2.push('H');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push('I');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push('J');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push('K');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
s2.push('L');
cout<<"Top s2: "<<s2.top()<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
cout<<"===================="<<endl;
stk<char> s3(s2);
cout<<"==== COPY S2 ==> S3 stack object ===="<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
cout<<"Empty s2: "<<s2.empty()<<endl;
cout<<"==== Create S3 stack object ===="<<endl;
cout<<"Size s3: "<<s3.size()<<endl;
cout<<"Capacity s3: "<<s3.capacity()<<endl;
cout<<"Empty s3: "<<s3.empty()<<endl;
cout<<"==========="<<endl;
stk<char> s4(move(s2));
cout<<"==== MOVE S2 ==> S4 stack object ===="<<endl;
cout<<"Size s2: "<<s2.size()<<endl;
cout<<"Capacity s2: "<<s2.capacity()<<endl;
cout<<"Empty s2: "<<s2.empty()<<endl;
cout<<"==== Create S4 stack object ===="<<endl;
cout<<"Size s4: "<<s4.size()<<endl;
cout<<"Capacity s4: "<<s4.capacity()<<endl;
cout<<"Empty s4: "<<s4.empty()<<endl;
cout<<"==========="<<endl;
stk <char>s5;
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
stk<char> s6;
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

