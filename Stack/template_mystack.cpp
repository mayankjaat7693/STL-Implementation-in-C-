#include<iostream>
#include<cstring>
#include<cstdint>
using namespace std;

template<typename T>
class stk
{
class stk_iterator
{
int index;
stk *_stk;
public:
// iterators constructor 
stk_iterator();
stk_iterator(stk* _stk,int index);

// Operator overloading
T& operator*();                                          // Access operator
T& operator->();                                         // Access operator
void operator++();                                         // Prefix-Increament operator
void operator++(int);                                      // postfix-Increament operator
bool operator==(const stk_iterator&other)const;            // iterator equality compare
bool operator!=(const stk_iterator&other)const;            // iterator inequality compare
};
private :
size_t cp;
size_t sz;
T *element;
T err;
public :
// Constructor 
stk();                                  // Defualt constructor
stk(const stk&other);                   // Copy constructor
stk(stk&&other);                        // Move constructor
stk(size_t cp);                         // Parameterized constructor

// Destructor
~stk();

// Element Access
T& top();                            // Top element access
T top()const;                        // Read-only top access

// Capacity Functions
bool empty();                          // Check stack empty
size_t size();                         // Number of elements
size_t capacity();                     // Capacity

// Modifiers
void push(const T&element);          // Add element
void push(T &&element);              // Move element
void pop();                            // Remove top element


// Assignment Operators
stk& operator=(const stk&other);       // Copy Assignment
stk& operator=(stk&&other);            // Move Assignment

// Comparison
bool operator==(const stk&other)const; // Equality Comparison
bool operator!=(const stk&other)const; // Inequality Comparison
bool operator<(const stk&other)const;  // Less-than Comparison
bool operator<=(const stk&other)const; // Less-than-equal-to Comparison
bool operator>(const stk&other)const;  // Greater-than Comparison
bool operator>=(const stk&other)const; // Greater-than-equal-to Comparison
int operator<=>(const stk&other)const;// Three-way Comparison (c++20)

// iterator
stk_iterator begin();              // Iterator begin
stk_iterator end();                // Iterator end

void clear();                     // Clear stack
void reserve(size_t cp);          // Reserve Memory
};

// Constructor 
template<typename T>
stk<T>::stk()                                  // Defualt constructor
{
this->sz=0;
this->cp=0;
this->err=T{};
this->element=nullptr;
}

template<typename T>
stk<T>::stk(const stk<T>&other)                   // Copy constructor
{
this->sz=0;
this->cp=0;
this->element=nullptr;
this->err=T{};
if(other.element)
{
this->cp=other.cp;
this->sz=other.sz;
this->element=new T[this->cp];
for(int i=0;i<this->sz;++i)this->element[i]=other.element[i];
}
}

template<typename T>
stk<T>::stk(stk<T>&&other)                        // Move constructor
{
this->err=T{};
this->sz=other.sz;
this->cp=other.cp;
this->element=other.element;
other.element=nullptr;
other.sz=0;
other.cp=0;
}

template<typename T>
stk<T>::stk(size_t cp)                         // Parameterized constructor
{
this->sz=0;
this->err=T{};
this->cp=cp;
this->element=new T[this->cp];
}
// Destructor
template<typename T>
stk<T>::~stk()
{
this->clear();
}

// Element Access
template<typename T>
T& stk<T>::top()                            // Top element access
{
if(this->sz<0 || this->sz>=this->cp)return err;
return this->element[this->sz-1];
}

template<typename T>
T stk<T>::top() const                       // Read-only top access
{
if(this->sz<0 || this->sz>=this->cp)return err;
return this->element[this->sz-1];
}

// Capacity Functions
template<typename T>
bool stk<T>::empty()                          // Check stack empty
{
return this->sz==0;
}

template<typename T>
size_t stk<T>::size()                         // Number of elements
{
return this->sz;
}

// Modifiers
template<typename T>
void stk<T>::push(const T&element)          // Add element
{
if(!this->element)
{
this->cp=1;
this->element=new T[this->cp];
this->element[this->sz++]=element;
return;
}
if(this->sz==this->cp)
{
T *tmp;
size_t cp;
cp=this->cp*2;
this->cp=cp;
tmp=new T[this->cp];
for(int i=0;i<this->sz;++i)tmp[i]=this->element[i];
delete []this->element;
this->element=tmp;
}
this->element[this->sz++]=element;
}

template<typename T>
void stk<T>::push(T &&element)              // Move element
{
if(!this->element)
{
this->cp=1;
this->element=new T[this->cp];
this->element[this->sz++]=element;
return;
}
if(this->sz==this->cp)
{
T *tmp;
size_t cp;
cp=this->cp*2;
this->cp=cp;
tmp=new T[this->cp];
for(int i=0;i<this->sz;++i)tmp[i]=this->element[i];
delete []this->element;
this->element=tmp;
}
this->element[this->sz++]=element;
}

template<typename T>
void stk<T>::pop()                            // Remove top element
{
if(this->sz>0 || this->cp>sz)--this->sz;
}

// Assignment Operators
template<typename T>
stk<T>& stk<T>::operator=(const stk<T>&other)       // Copy Assignment
{
if(!this->element && !other.element)return *this;
if(!other.element)
{
this->element=nullptr;
this->sz=0;
return *this;
}
if(!this->element)
{
this->sz=other.sz;
this->cp=other.cp;
this->element=new T[this->cp];
for(int i=0;i<this->sz;++i)this->element[i]=other.element[i];
return *this;
}
if(this->cp<other.cp)
{
this->clear();
this->cp=other.cp;
this->element=new T[this->cp];
}
this->sz=other.sz;
for(int i=0;i<this->sz;++i)this->element[i]=other.element[i];
return *this;
}

template<typename T>
stk<T>& stk<T>::operator=(stk<T>&&other)            // Move Assignment
{
if(!other.element && !this->element)return *this;
if(!other.element)
{
this->element=nullptr;
this->sz=0;
return *this;
}
if(!this->element)
{
this->cp=other.cp;
this->sz=other.sz;
this->element=other.element;
other.element=nullptr;
other.sz=0;
other.cp=0;
return *this;
}
if(this->cp<other.cp)
{
this->clear();
this->cp=other.cp;
this->sz=other.sz;
this->element=other.element;
other.element=nullptr;
other.sz=0;
other.cp=0;
}
else
{
this->sz=other.sz;
for(int i=0;i<this->sz;++i)this->element[i]=other.element[i];
other.clear();
other.element=nullptr;
other.sz=0;
other.cp=0;
}
return *this;
}

// Comparison
template<typename T>
bool stk<T>::operator==(const stk<T>&other)const // Equality Comparison
{
return this->sz==other.sz;
}

template<typename T>
bool stk<T>::operator!=(const stk<T>&other)const // Inequality Comparison
{
return this->sz!=other.sz;
}

template<typename T>
bool stk<T>::operator<(const stk<T>&other)const  // Less-than Comparison
{
return this->sz<other.sz;
}

template<typename T>
bool stk<T>::operator<=(const stk<T>&other)const // Less-than-equal-to Comparison
{
return this->sz<=other.sz;
}

template<typename T>
bool stk<T>::operator>(const stk<T>&other)const  // Greater-than Comparison
{
return this->sz>other.sz;
}

template<typename T>
bool stk<T>::operator>=(const stk<T>&other)const // Greater-than-equal-to Comparison
{
return this->sz>=other.sz;
}

template<typename T>
int stk<T>::operator<=>(const stk<T>&other)const// Three-way Comparison (c++20)
{
return this->sz-other.sz;
}

template<typename T>
void stk<T>::clear()                          // Clear stack
{
if(!this->element)return;
while(!(this->empty()))this->pop();
delete []this->element;
this->element=nullptr;
this->sz=0;
this->cp=0;
}

template<typename T>
void stk<T>::reserve(size_t cp)          // Reserve Memory
{
if(this->cp<cp)
{
this->cp=cp;
this->element=new T[this->cp];
}
}

template<typename T>
size_t stk<T>::capacity()
{
return this->cp;
}

template<typename T>
typename stk<T>::stk_iterator stk<T>::begin()
{
return stk_iterator(this,0);
}

template<typename T>
typename stk<T>::stk_iterator stk<T>::end()
{
return stk_iterator(this,this->sz);
}

// iterators constructor 
template<typename T>
stk<T>::stk_iterator::stk_iterator()
{
this->_stk=nullptr;
this->index=0;
}

template<typename T>
stk<T>::stk_iterator::stk_iterator(stk* _stk,int index)
{
this->_stk=_stk;
this->index=index;
}

// Operator overloading
template<typename T>
                  // Access operator
T& stk<T>::stk_iterator::operator*()
{
return this->_stk->element[this->index];
}

template<typename T>
T& stk<T>::stk_iterator::operator->()                         // Access operator
{
return this->_stk->element[this->index];
}

template<typename T>
void stk<T>::stk_iterator::operator++()                                         // Prefix-Increament operator
{
if(this->index<0)return;
if(this->_stk)++this->index;
}

template<typename T>
void stk<T>::stk_iterator::operator++(int)                                      // postfix-Increament operator
{
if(this->index<0)return;
if(this->_stk)this->index++;
}

template<typename T>
bool stk<T>::stk_iterator::operator==(const stk_iterator&other)const            // iterator equality compare
{
return this->index==other.index;
}

template<typename T>
bool stk<T>::stk_iterator::operator!=(const stk_iterator&other)const            // iterator inequality compare
{
return this->index!=other.index;
}

int main()
{
cout<<"=== Create int type stack object ==="<<endl;
stk<int> s1;
cout<<"Size: "<<s1.size()<<endl;
cout<<"Top: "<<s1.top()<<endl;
cout<<"Capacity: "<<s1.capacity()<<endl;
cout<<"Empty: "<<s1.empty()<<endl;
cout<<"-------------"<<endl;
cout<<"=== Push on stack ==="<<endl;
s1.push(10);
s1.push(20);
s1.push(30);
s1.push(40);
s1.push(50);
s1.push(60);
s1.push(70);
s1.push(80);
s1.push(90);
auto it=s1.begin();
auto ed=s1.end();
for(;it!=ed;++it)cout<<*it<<endl;
cout<<"--------------"<<endl;
cout<<"=== Pop on stack ==="<<endl;
cout<<"Top: "<<s1.top()<<endl;
cout<<"--- after pop ---"<<endl;
s1.pop();
cout<<"Top: "<<s1.top()<<endl;
cout<<"-----------"<<endl;
s1.push(move(200));
cout<<"Move element: "<<s1.top()<<endl;
cout<<"--- after move element ---"<<endl;
cout<<"Top: "<<s1.top()<<endl;
cout<<"-------------"<<endl;
cout<<"==== Copy Constructor ===="<<endl;
stk<int> s2(s1);
cout<<"Size: "<<s2.size()<<endl;
cout<<"Top: "<<s2.top()<<endl;
cout<<"Capacity: "<<s2.capacity()<<endl;
cout<<"Empty: "<<s2.empty()<<endl;
auto it2=s2.begin();
auto ed2=s2.end();
for(;it2!=ed2;++it2)cout<<*it2<<endl;
cout<<"-------------"<<endl;
cout<<"==== Move Constructor ===="<<endl;
stk<int> s3(move(s1));
cout<<"Size: "<<s3.size()<<endl;
cout<<"Top: "<<s3.top()<<endl;
cout<<"Capacity: "<<s3.capacity()<<endl;
cout<<"Empty: "<<s3.empty()<<endl;
auto it3=s3.begin();
auto ed3=s3.end();
for(;it3!=ed3;++it3)cout<<*it3<<endl;
cout<<"-------------"<<endl;
cout<<"Size: "<<s1.size()<<endl;
cout<<"Top: "<<s1.top()<<endl;
cout<<"Capacity: "<<s1.capacity()<<endl;
cout<<"Empty: "<<s1.empty()<<endl;
for(;it!=ed;++it)cout<<*it<<endl;
cout<<"==== Copy Assignment ===="<<endl;
stk<int> s4;
s4=s2;
cout<<"Size: "<<s4.size()<<endl;
cout<<"Top: "<<s4.top()<<endl;
cout<<"Capacity: "<<s4.capacity()<<endl;
cout<<"Empty: "<<s4.empty()<<endl;
auto it4=s4.begin();
auto ed4=s4.end();
for(;it4!=ed4;++it4)cout<<*it4<<endl;
cout<<"-------------"<<endl;
cout<<"==== Move Assignment ===="<<endl;
stk<int> s5;
s5=move(s2);
cout<<"Size: "<<s5.size()<<endl;
cout<<"Top: "<<s5.top()<<endl;
cout<<"Capacity: "<<s5.capacity()<<endl;
cout<<"Empty: "<<s5.empty()<<endl;
auto it5=s5.begin();
auto ed5=s5.end();
for(;it5!=ed5;++it5)cout<<*it5<<endl;
cout<<"-------------"<<endl;
cout<<"Size: "<<s2.size()<<endl;
cout<<"Top: "<<s2.top()<<endl;
cout<<"Capacity: "<<s2.capacity()<<endl;
cout<<"Empty: "<<s2.empty()<<endl;
cout<<"--------------"<<endl;
cout<<"=== Create char type stack object ==="<<endl;
stk<char> s11;
cout<<"Size: "<<s11.size()<<endl;
cout<<"Top: "<<s11.top()<<endl;
cout<<"Capacity: "<<s11.capacity()<<endl;
cout<<"Empty: "<<s11.empty()<<endl;
cout<<"-------------"<<endl;
cout<<"=== Push on stack ==="<<endl;
s11.push('A');
s11.push('B');
s11.push('C');
s11.push('D');
s11.push('E');
s11.push('F');
s11.push('G');
s11.push('H');
s11.push('I');
auto it11=s11.begin();
auto ed11=s11.end();
for(;it11!=ed11;++it11)cout<<*it11<<endl;
cout<<"--------------"<<endl;
cout<<"=== Pop on stack ==="<<endl;
cout<<"Top: "<<s11.top()<<endl;
cout<<"--- after pop ---"<<endl;
s11.pop();
cout<<"Top: "<<s11.top()<<endl;
cout<<"-----------"<<endl;
s11.push(move('J'));
cout<<"Move element: "<<s11.top()<<endl;
cout<<"--- after move element ---"<<endl;
cout<<"Top: "<<s11.top()<<endl;
cout<<"-------------"<<endl;
cout<<"==== Copy Constructor ===="<<endl;
stk<char> s12(s11);
cout<<"Size: "<<s12.size()<<endl;
cout<<"Top: "<<s12.top()<<endl;
cout<<"Capacity: "<<s12.capacity()<<endl;
cout<<"Empty: "<<s12.empty()<<endl;
auto it12=s12.begin();
auto ed12=s12.end();
for(;it12!=ed12;++it12)cout<<*it12<<endl;
cout<<"-------------"<<endl;
cout<<"==== Move Constructor ===="<<endl;
stk<char> s13(move(s11));
cout<<"Size: "<<s13.size()<<endl;
cout<<"Top: "<<s13.top()<<endl;
cout<<"Capacity: "<<s13.capacity()<<endl;
cout<<"Empty: "<<s13.empty()<<endl;
auto it13=s13.begin();
auto ed13=s13.end();
for(;it13!=ed13;++it13)cout<<*it13<<endl;
cout<<"-------------"<<endl;
cout<<"Size: "<<s11.size()<<endl;
cout<<"Top: "<<s11.top()<<endl;
cout<<"Capacity: "<<s11.capacity()<<endl;
cout<<"Empty: "<<s11.empty()<<endl;
for(;it11!=ed11;++it11)cout<<*it11<<endl;
cout<<"==== Copy Assignment ===="<<endl;
stk<char> s14;
s14=s12;
cout<<"Size: "<<s14.size()<<endl;
cout<<"Top: "<<s14.top()<<endl;
cout<<"Capacity: "<<s14.capacity()<<endl;
cout<<"Empty: "<<s14.empty()<<endl;
auto it14=s14.begin();
auto ed14=s14.end();
for(;it14!=ed14;++it14)cout<<*it14<<endl;
cout<<"-------------"<<endl;
cout<<"==== Move Assignment ===="<<endl;
stk<char> s15;
s15=move(s12);
cout<<"Size: "<<s15.size()<<endl;
cout<<"Top: "<<s15.top()<<endl;
cout<<"Capacity: "<<s15.capacity()<<endl;
cout<<"Empty: "<<s15.empty()<<endl;
auto it15=s15.begin();
auto ed15=s15.end();
for(;it15!=ed15;++it15)cout<<*it15<<endl;
cout<<"-------------"<<endl;
cout<<"Size: "<<s12.size()<<endl;
cout<<"Top: "<<s12.top()<<endl;
cout<<"Capacity: "<<s12.capacity()<<endl;
cout<<"Empty: "<<s12.empty()<<endl;
cout<<"--------------"<<endl;
cout<<"=== Create string type stack object ==="<<endl;
stk<string> s21;
cout<<"Size: "<<s21.size()<<endl;
cout<<"Top: "<<s21.top()<<endl;
cout<<"Capacity: "<<s21.capacity()<<endl;
cout<<"Empty: "<<s21.empty()<<endl;
cout<<"-------------"<<endl;
cout<<"=== Push on stack ==="<<endl;
s21.push("Ujjain");
s21.push("Delhi");
s21.push("Agra");
s21.push("pune");
s21.push("jaipur");
s21.push("Noida");
s21.push("Mumbai");
s21.push("Indore");
s21.push("Goa");
auto it21=s21.begin();
auto ed21=s21.end();
for(;it21!=ed21;++it21)cout<<*it21<<endl;
cout<<"--------------"<<endl;
cout<<"=== Pop on stack ==="<<endl;
cout<<"Top: "<<s21.top()<<endl;
cout<<"--- after pop ---"<<endl;
s21.pop();
cout<<"Top: "<<s21.top()<<endl;
cout<<"-----------"<<endl;
s21.push(move("Nagpur"));
cout<<"Move element: "<<s21.top()<<endl;
cout<<"--- after move element ---"<<endl;
cout<<"Top: "<<s21.top()<<endl;
cout<<"-------------"<<endl;
cout<<"==== Copy Constructor ===="<<endl;
stk<string> s22(s21);
cout<<"Size: "<<s22.size()<<endl;
cout<<"Top: "<<s22.top()<<endl;
cout<<"Capacity: "<<s22.capacity()<<endl;
cout<<"Empty: "<<s22.empty()<<endl;
auto it22=s22.begin();
auto ed22=s22.end();
for(;it22!=ed22;++it22)cout<<*it22<<endl;
cout<<"-------------"<<endl;
cout<<"==== Move Constructor ===="<<endl;
stk<string> s23(move(s21));
cout<<"Size: "<<s23.size()<<endl;
cout<<"Top: "<<s23.top()<<endl;
cout<<"Capacity: "<<s23.capacity()<<endl;
cout<<"Empty: "<<s23.empty()<<endl;
auto it23=s23.begin();
auto ed23=s23.end();
for(;it23!=ed23;++it23)cout<<*it23<<endl;
cout<<"-------------"<<endl;
cout<<"Size: "<<s21.size()<<endl;
cout<<"Top: "<<s21.top()<<endl;
cout<<"Capacity: "<<s21.capacity()<<endl;
cout<<"Empty: "<<s21.empty()<<endl;
for(;it21!=ed21;++it21)cout<<*it21<<endl;
cout<<"==== Copy Assignment ===="<<endl;
stk<string> s24;
s24=s22;
cout<<"Size: "<<s24.size()<<endl;
cout<<"Top: "<<s24.top()<<endl;
cout<<"Capacity: "<<s24.capacity()<<endl;
cout<<"Empty: "<<s24.empty()<<endl;
auto it24=s24.begin();
auto ed24=s24.end();
for(;it24!=ed24;++it24)cout<<*it24<<endl;
cout<<"-------------"<<endl;
cout<<"==== Move Assignment ===="<<endl;
stk<string> s25;
s25=move(s22);
cout<<"Size: "<<s25.size()<<endl;
cout<<"Top: "<<s25.top()<<endl;
cout<<"Capacity: "<<s25.capacity()<<endl;
cout<<"Empty: "<<s25.empty()<<endl;
auto it25=s25.begin();
auto ed25=s25.end();
for(;it25!=ed25;++it25)cout<<*it25<<endl;
cout<<"-------------"<<endl;
cout<<"Size: "<<s22.size()<<endl;
cout<<"Top: "<<s22.top()<<endl;
cout<<"Capacity: "<<s22.capacity()<<endl;
cout<<"Empty: "<<s22.empty()<<endl;
cout<<"--------------"<<endl;
return 0;
}



