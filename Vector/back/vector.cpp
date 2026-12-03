#include<iostream>
#include<cstdint>
#include<cstring>
using namespace std;


class vec_iterator;
class vec
{
private  :
int *ptr;
size_t sz;
size_t cp;
public :
vec();
vec(const vec&other);
vec(vec&&other);
~vec();
vec& operator=(const vec&other);
vec& operator=(vec&&other);
void push_back(int data);
void pop_back();
void emplace_back(int data);
void erase(unsigned int index);
void clear();
void swap(vec&other);
size_t size();
size_t capacity();
int& operator[](unsigned int index);
vec_iterator begin();
vec_iterator end();
int at(unsigned int index);
int front();
int back();
bool empty();
void reserve(size_t size);
};
class vec_iterator
{
private:
vec *v_ptr;
unsigned int index;
public:
vec_iterator(vec *v_ptr,unsigned int index);
int operator*();
int operator!=(vec_iterator&other);
void operator++();
void operator++(int);
};
vec::vec()
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
}
vec::vec(const vec&other)
{
this->sz=0;
this->ptr=nullptr;
this->cp=0;
if(other.ptr)
{
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new int[this->cp];
memcpy(this->ptr,other.ptr,sizeof(int)*this->sz);
}
}
vec::vec(vec&&other)
{
this->sz=0;
this->cp=0;
this->ptr=nullptr;
if(other.ptr)
{
this->ptr=other.ptr;
this->sz=other.sz;
this->cp=other.cp;
other.sz=0;
other.cp=0;
other.ptr=nullptr;
}
}
vec::~vec()
{
delete []this->ptr;
}
vec& vec::operator=(const vec&other)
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
this->ptr=nullptr;
this->sz=0;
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
vec& vec::operator=(vec&&other)
{
if(this->ptr==other.ptr)return *this;
if(!this->ptr && !other.ptr)return *this;
if(!this->ptr)
{
this->ptr=other.ptr;
this->sz=other.sz;
this->cp=other.cp;
other.sz=0;
other.ptr=nullptr;
other.cp=0;
return *this;
}
if(!other.ptr)
{
this->ptr=nullptr;
this->sz=0;
return *this;
}
if(this->cp<other.cp)
{
delete []this->ptr;
this->ptr=other.ptr;
this->cp=other.cp;
other.ptr=nullptr;
other.cp=0;
other.sz=0;
}
else
{
this->sz=other.sz;
this->ptr=other.ptr;
other.ptr=nullptr;
other.sz=0;
}
return *this;
}
void vec::push_back(int data)
{
if(this->sz==0)
{
this->cp=1;
this->ptr=new int[this->cp];
this->ptr[this->sz]=data;
++(this->sz);
return;
}
if(this->sz==this->cp)
{
unsigned int cp;
cp=this->cp*2;
this->cp=cp;
int *tmp;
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
void vec::pop_back()
{
if(this->sz>0)--(this->sz);
}
void vec::emplace_back(int data)
{
this->ptr[this->sz]=data;
++(this->sz);
}

void vec::erase(unsigned int index)
{
if(index<0 && index>=this->sz)throw out_of_range("Invalid index");
for(int i=index;i<this->sz-1;++i)this->ptr[i]=this->ptr[i+1];
--(this->sz);
}
void vec::clear()
{
while(this->sz!=0)--(this->sz);
}
void vec::swap(vec&other)
{
int *tmp;
if(this->cp>other.cp)
{
tmp=new int[this->cp];
memcpy(tmp,this->ptr,sizeof(int)*this->sz);
size_t sz=this->sz;
this->sz=other.sz;
memcpy(this->ptr,other.ptr,sizeof(int)*this->sz);
delete []other.ptr;
other.cp=sz+1;
other.sz=sz;
other.ptr=new int[other.cp];
memcpy(other.ptr,tmp,sizeof(int)*other.sz);
}
else
{
tmp=new int[this->cp];
memcpy(tmp,this->ptr,sizeof(int)*this->sz);
size_t sz1=this->sz;
size_t cp=this->cp;
delete []this->ptr;
this->cp=other.cp;
this->ptr=new int[this->cp];
this->sz=other.sz;
memcpy(this->ptr,other.ptr,sizeof(int)*this->sz);
delete []other.ptr;
other.cp=cp;
other.sz=sz1;
other.ptr=new int[other.cp];
memcpy(other.ptr,tmp,sizeof(int)*other.sz);
}
}
size_t vec::size()
{
return this->sz;
}
size_t vec::capacity()
{
return this->cp;
}
int& vec::operator[](unsigned int index)
{
if(index<0 && index>=this->sz)throw out_of_range("Invalid index");
return this->ptr[index];
}
vec_iterator vec::begin()
{
return vec_iterator(this,0);
}
vec_iterator vec::end()
{
return vec_iterator(this,this->sz);
}
int vec::at(unsigned int index)
{
if(index<0 && index>=this->sz)throw out_of_range("Invalid index");
return this->ptr[index];
}
int vec::front()
{
return this->ptr[0];
}
int vec::back()
{
return this->ptr[this->sz-1];
}
bool vec::empty()
{
return this->sz==0;
}
void vec::reserve(size_t size)
{
if(!this->ptr)
{
this->cp=size;
this->ptr=new int[this->cp];
return;
}
if(this->cp>size)
{
return;
}
int *tmp;
tmp=new int[this->sz];
memcpy(tmp,this->ptr,sizeof(int)*this->sz);
delete []this->ptr;
this->cp=size;
this->ptr=new int[this->cp];
memcpy(this->ptr,tmp,sizeof(int)*this->sz);
}
vec_iterator::vec_iterator(vec *v_ptr,unsigned int index)
{
this->v_ptr=v_ptr;
this->index=index;
}
int vec_iterator::operator*()
{
return (*(this->v_ptr))[this->index];
}
int vec_iterator::operator!=(vec_iterator&other)
{
return this->index!=other.index;
}
void vec_iterator::operator++()
{
if(this->index < this->v_ptr->size())++(this->index);
}
void vec_iterator::operator++(int)
{
if(this->index < this->v_ptr->size())this->index++;
}

int main()
{
vec s1;
cout<<"==== S1 Creater ===="<<endl;
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl;
cout<<"=========="<<endl;
cout<<"==== Push back ===="<<endl;
s1.push_back(10);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl;
s1.push_back(20);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(30);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(40);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(50);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(60);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(70);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(80);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(90);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(100);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
s1.push_back(110);
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl ;
cout<<"=============="<<endl;
cout<<"Front: "<<s1.front()<<endl;
cout<<"Back: "<<s1.back()<<endl;
cout<<"at index 2: "<<s1.at(2)<<endl;
cout<<"at index 3: "<<s1.at(3)<<endl;
cout<<"at index 4: "<<s1.at(4)<<endl;
cout<<"at index 5: "<<s1.at(5)<<endl;
cout<<"==================="<<endl;
s1.pop_back();
s1.pop_back();
cout<<"==== S1 PopBack ===="<<endl;
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl;
cout<<"Front: "<<s1.front()<<endl;
cout<<"Back: "<<s1.back()<<endl;
cout<<"============="<<endl;
vec s2(s1);
cout<<"==== Copy S1 -> S2  ===="<<endl;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S1: "<<s2.empty()<<endl;
cout<<"=========="<<endl;
cout<<"==== Check ===="<<endl;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S1: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl ;
cout<<"=============="<<endl;
cout<<"Front: "<<s2.front()<<endl;
cout<<"Back: "<<s2.back()<<endl;
cout<<"at index 2: "<<s2.at(2)<<endl;
cout<<"at index 3: "<<s2.at(3)<<endl;
cout<<"at index 4: "<<s2.at(4)<<endl;
cout<<"at index 5: "<<s2.at(5)<<endl;
cout<<"==================="<<endl;
vec s3(move(s1));
cout<<"==== Move S1 => S3 ===="<<endl;
cout<<"Size of S1: "<<s1.size()<<endl;
cout<<"Capacity of S1: "<<s1.capacity()<<endl;
cout<<"Empty S1: "<<s1.empty()<<endl;
cout<<"============"<<endl;
cout<<"at index 0: "<<s3.at(0)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl;
cout<<"==========="<<endl;
cout<<"at index 1: "<<s3.at(1)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"==========="<<endl;
cout<<"at index 2: "<<s3.at(2)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"==========="<<endl;
cout<<"at index 3: "<<s3.at(3)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"==========="<<endl;
cout<<"at index 4: "<<s3.at(4)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"=========="<<endl;
cout<<"at index 5: "<<s3.at(5)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"==========="<<endl;
cout<<"at index 6: "<<s3.at(6)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"==========="<<endl;
cout<<"at index 7: "<<s3.at(7)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"==========="<<endl;
cout<<"at index 8: "<<s3.at(8)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"==========="<<endl;
cout<<"at index 9: "<<s3.at(9)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"==========="<<endl;
cout<<"at index 10: "<<s3.at(10)<<endl;
cout<<"Size of S3: "<<s3.size()<<endl;
cout<<"Capacity of S3: "<<s3.capacity()<<endl;
cout<<"Empty S3: "<<s3.empty()<<endl ;
cout<<"=========="<<endl;
cout<<"Front: "<<s3.front()<<endl;
cout<<"Back: "<<s3.back()<<endl;
cout<<"at index 2: "<<s3.at(2)<<endl;
cout<<"at index 3: "<<s3.at(3)<<endl;
cout<<"at index 4: "<<s3.at(4)<<endl;
cout<<"at index 5: "<<s3.at(5)<<endl;
cout<<"=========="<<endl;
vec s4;
s4=s2;
cout<<"==== Copy Assignment S4 = S2 ==="<<endl;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl;
cout<<"Size of S4: "<<s4.size()<<endl;
cout<<"Capacity of S4: "<<s4.capacity()<<endl;
cout<<"Empty S4: "<<s4.empty()<<endl ;
cout<<"==================="<<endl;
vec s5;
s5=move(s2);
cout<<"==== Move Assignment S5 = S2 ===="<<endl;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl;
cout<<"Size of S5: "<<s5.size()<<endl;
cout<<"Capacity of S5: "<<s5.capacity()<<endl;
cout<<"Empty S5: "<<s5.empty()<<endl ;
cout<<"==================="<<endl;
s5.erase(0);
cout<<"front: "<<s5.front()<<endl;
cout<<"at index 5: "<<s5.at(5)<<endl;
s5.erase(5);
cout<<"at index 5: "<<s5.at(5)<<endl;
s5.reserve(40);
cout<<"Capacity S5: "<<s5.capacity()<<endl;
s5.reserve(10);
cout<<"Capacity S5: "<<s5.capacity()<<endl;
s5.reserve(5);
cout<<"Capacity S5: "<<s5.capacity()<<endl;
s5.reserve(40);
cout<<"Capacity S5: "<<s5.capacity()<<endl;
s5.clear();
cout<<"Size of S5: "<<s5.size()<<endl;
cout<<"Capacity of S5: "<<s5.capacity()<<endl;
cout<<"Empty S5: "<<s5.empty()<<endl ;
cout<<"==================="<<endl;


return 0;
}
