#include<iostream>
#include<cstdint>
#include<cstring>
using namespace std;

template<typename T>
class vec_iterator;

template<typename T>
class vec
{
private  :
T *ptr;
size_t sz;
size_t cp;
public :
vec();
vec(const vec<T>&other);
vec(vec<T>&&other);
~vec();
vec& operator=(const vec<T>&other);
vec& operator=(vec<T>&&other);
void push_back(T data);
void pop_back();
void emplace_back(T data);
void erase(unsigned int index);
void clear();
void swap(vec<T>&other);
size_t size();
size_t capacity();
T& operator[](unsigned int index);
vec_iterator<T> begin();
vec_iterator<T> end();
T at(unsigned int index);
T front();
T back();
bool empty();
void reserve(size_t size);
};
template<typename T>
class vec_iterator
{
private:
vec<T> *v_ptr;
unsigned int index;
public:
vec_iterator(vec<T> *v_ptr,unsigned int index);
T operator*();
bool operator!=(vec_iterator<T>&other);
void operator++();
void operator++(int);
};
template<typename T>
vec<T>::vec()
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
}
template<typename T>
vec<T>::vec(const vec<T>&other)
{
this->sz=0;
this->ptr=nullptr;
this->cp=0;
if(other.ptr)
{
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new T[this->cp];
memcpy(this->ptr,other.ptr,sizeof(T)*this->sz);
}
}

template<typename T>
vec<T>::vec(vec<T>&&other)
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
template<typename T>
vec<T>::~vec()
{
delete []this->ptr;
}
template<typename T>
vec<T>& vec<T>::operator=(const vec<T>&other)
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
this->ptr=nullptr;
this->sz=0;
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
vec<T>& vec<T>::operator=(vec<T>&&other)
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
template<typename T>
void vec<T>::push_back(T data)
{
if(this->sz==0)
{
this->cp=1;
this->ptr=new T[this->cp];
this->ptr[this->sz]=data;
++(this->sz);
return;
}
if(this->sz==this->cp)
{
unsigned int cp;
cp=this->cp*2;
this->cp=cp;
T *tmp;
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
void vec<T>::pop_back()
{
if(this->sz>0)--(this->sz);
}
template<typename T>
void vec<T>::emplace_back(T data)
{
this->ptr[this->sz]=data;
++(this->sz);
}

template<typename T>
void vec<T>::erase(unsigned int index)
{
if(index<0 && index>=this->sz)throw out_of_range("Invalid index");
for(int i=index;i<this->sz-1;++i)this->ptr[i]=this->ptr[i+1];
--(this->sz);
}
template<typename T>
void vec<T>::clear()
{
while(this->sz!=0)--(this->sz);
}
template<typename T>
void vec<T>::swap(vec<T>&other)
{
T *tmp;
if(this->cp>other.cp)
{
tmp=new T[this->cp];
memcpy(tmp,this->ptr,sizeof(T)*this->sz);
size_t sz=this->sz;
this->sz=other.sz;
memcpy(this->ptr,other.ptr,sizeof(T)*this->sz);
delete []other.ptr;
other.cp=sz+1;
other.sz=sz;
other.ptr=new T[other.cp];
memcpy(other.ptr,tmp,sizeof(T)*other.sz);
}
else
{
tmp=new T[this->cp];
memcpy(tmp,this->ptr,sizeof(T)*this->sz);
size_t sz1=this->sz;
size_t cp=this->cp;
delete []this->ptr;
this->cp=other.cp;
this->ptr=new T[this->cp];
this->sz=other.sz;
memcpy(this->ptr,other.ptr,sizeof(T)*this->sz);
delete []other.ptr;
other.cp=cp;
other.sz=sz1;
other.ptr=new T[other.cp];
memcpy(other.ptr,tmp,sizeof(T)*other.sz);
}
}
template<typename T>
size_t vec<T>::size()
{
return this->sz;
}
template<typename T>
size_t vec<T>::capacity()
{
return this->cp;
}
template<typename T>
T& vec<T>::operator[](unsigned int index)
{
if(index<0 && index>=this->sz)throw out_of_range("Invalid index");
return this->ptr[index];
}
template<typename T>
vec_iterator<T> vec<T>::begin()
{
return vec_iterator(this,0);
}
template<typename T>
vec_iterator<T> vec<T>::end()
{
return vec_iterator(this,this->sz);
}
template<typename T>
T vec<T>::at(unsigned int index)
{
if(index<0 && index>=this->sz)throw out_of_range("Invalid index");
return this->ptr[index];
}
template<typename T>
T vec<T>::front()
{
return this->ptr[0];
}
template<typename T>
T vec<T>::back()
{
return this->ptr[this->sz-1];
}

template<typename T>
bool vec<T>::empty()
{
return this->sz==0;
}

template<typename T>
void vec<T>::reserve(size_t size)
{
if(!this->ptr)
{
this->cp=size;
this->ptr=new T[this->cp];
return;
}
if(this->cp>size)
{
return;
}
T *tmp;
tmp=new T[this->sz];
memcpy(tmp,this->ptr,sizeof(T)*this->sz);
delete []this->ptr;
this->cp=size;
this->ptr=new T[this->cp];
memcpy(this->ptr,tmp,sizeof(T)*this->sz);
}
template<typename T>
vec_iterator<T>::vec_iterator(vec<T> *v_ptr,unsigned int index)
{
this->v_ptr=v_ptr;
this->index=index;
}
template<typename T>
T vec_iterator<T>::operator*()
{
return (*(this->v_ptr))[this->index];
}
template<typename T>
bool vec_iterator<T>::operator!=(vec_iterator<T>&other)
{
return this->index!=other.index;
}
template<typename T>
void vec_iterator<T>::operator++()
{
if(this->index < this->v_ptr->size())++(this->index);
}
template<typename T>
void vec_iterator<T>::operator++(int)
{
if(this->index < this->v_ptr->size())this->index++;
}

int main()
{
vec<int>s1;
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
vec<int> s2(s1);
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
vec<int> s3(move(s1));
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
vec<int> s4;
s4=s2;
cout<<"==== Copy Assignment S4 = S2 ==="<<endl;
cout<<"Size of S2: "<<s2.size()<<endl;
cout<<"Capacity of S2: "<<s2.capacity()<<endl;
cout<<"Empty S2: "<<s2.empty()<<endl;
cout<<"Size of S4: "<<s4.size()<<endl;
cout<<"Capacity of S4: "<<s4.capacity()<<endl;
cout<<"Empty S4: "<<s4.empty()<<endl ;
cout<<"==================="<<endl;
vec<int> s5;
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
s5.clear();
cout<<"Size of S5: "<<s5.size()<<endl;
cout<<"Capacity of S5: "<<s5.capacity()<<endl;
cout<<"Empty S5: "<<s5.empty()<<endl ;
cout<<"==================="<<endl;
vec<char>s6;
cout<<"==== Create char type vector ===="<<endl;
cout<<"Size of S6: "<<s6.size()<<endl;
cout<<"Capacity of S6: "<<s6.capacity()<<endl;
cout<<"Empty S6: "<<s6.empty()<<endl ;
s6.push_back('A');
s6.push_back('B');
s6.push_back('C');
cout<<"Size of S6: "<<s6.size()<<endl;
cout<<"Capacity of S6: "<<s6.capacity()<<endl;
cout<<"Empty S6: "<<s6.empty()<<endl ;
cout<<"-------------"<<endl;
cout<<"at index 0: "<<s6.at(0)<<endl;
cout<<"at index 1: "<<s6.at(1)<<endl;
cout<<"at index 2: "<<s6.at(2)<<endl;
cout<<"==================="<<endl;
s6.erase(3);
cout<<"front: "<<s6.front()<<endl;
cout<<"at index 6: "<<s6.at(0)<<endl;
s6.erase(1);
cout<<"at index 6: "<<s6.at(1)<<endl;
s6.clear();
cout<<"Size of S6: "<<s6.size()<<endl;
cout<<"Capacity of S6: "<<s6.capacity()<<endl;
cout<<"Empty S6: "<<s6.empty()<<endl ;
cout<<"==================="<<endl;
vec<string>s7;
cout<<"==== Create string type vector ===="<<endl;
cout<<"Size of S7: "<<s7.size()<<endl;
cout<<"Capacity of S7: "<<s7.capacity()<<endl;
cout<<"Empty S7: "<<s7.empty()<<endl ;
s7.push_back("Ujjain");
s7.push_back("Indore");
s7.push_back("Pune");
cout<<"Size of S7: "<<s7.size()<<endl;
cout<<"Capacity of S7: "<<s7.capacity()<<endl;
cout<<"Empty S7: "<<s7.empty()<<endl ;
cout<<"-------------"<<endl;
cout<<"at index 0: "<<s7.at(0)<<endl;
cout<<"at index 1: "<<s7.at(1)<<endl;
cout<<"at index 2: "<<s7.at(2)<<endl;
cout<<"==================="<<endl;
s7.erase(2);
cout<<"front: "<<s7.front()<<endl;
cout<<"at index 7: "<<s7.at(0)<<endl;
s6.erase(1);
cout<<"at index 7: "<<s7.at(1)<<endl;
s6.clear();
cout<<"Size of S7: "<<s7.size()<<endl;
cout<<"Capacity of S7: "<<s7.capacity()<<endl;
cout<<"Empty S7: "<<s7.empty()<<endl ;
cout<<"==================="<<endl;



return 0;
}
