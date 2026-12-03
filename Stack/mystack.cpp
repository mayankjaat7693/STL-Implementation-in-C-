#include<iostream>
#include<cstring>
#include<cstdint>
using namespace std;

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
int& operator*();                                          // Access operator
int& operator->();                                         // Access operator
void operator++();                                         // Prefix-Increament operator
void operator++(int);                                      // postfix-Increament operator
bool operator==(const stk_iterator&other)const;            // iterator equality compare
bool operator!=(const stk_iterator&other)const;            // iterator inequality compare
};
private :
size_t cp;
size_t sz;
int *element;
int err;
public :
// Constructor 
stk();                                  // Defualt constructor
stk(const stk&other);                   // Copy constructor
stk(stk&&other);                        // Move constructor
stk(size_t cp);                         // Parameterized constructor

// Destructor
~stk();

// Element Access
int& top();                            // Top element access
int top()const;                        // Read-only top access

// Capacity Functions
bool empty();                          // Check stack empty
size_t size();                         // Number of elements
size_t capacity();                     // Capacity

// Modifiers
void push(const int&element);          // Add element
void push(int &&element);              // Move element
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
stk::stk()                                  // Defualt constructor
{
this->sz=0;
this->cp=0;
this->err=int{};
this->element=nullptr;
}

stk::stk(const stk&other)                   // Copy constructor
{
this->sz=0;
this->cp=0;
this->element=nullptr;
this->err=int{};
if(other.element)
{
this->cp=other.cp;
this->sz=other.sz;
this->element=new int[this->cp];
memcpy(this->element,other.element,sizeof(int)*this->sz);
}
}

stk::stk(stk&&other)                        // Move constructor
{
this->err=int{};
this->sz=other.sz;
this->cp=other.cp;
this->element=other.element;
other.element=nullptr;
other.sz=0;
other.cp=0;
}

stk::stk(size_t cp)                         // Parameterized constructor
{
this->sz=0;
this->err=int{};
this->cp=cp;
this->element=new int[this->cp];
}
// Destructor
stk::~stk()
{
this->clear();
}

// Element Access
int& stk::top()                            // Top element access
{
if(this->sz<0 || this->sz>=this->cp)return err;
return this->element[this->sz-1];
}

int stk::top() const                       // Read-only top access
{
if(this->sz<0 || this->sz>=this->cp)return err;
return this->element[this->sz-1];
}

// Capacity Functions
bool stk::empty()                          // Check stack empty
{
return this->sz==0;
}

size_t stk::size()                         // Number of elements
{
return this->sz;
}

// Modifiers
void stk::push(const int&element)          // Add element
{
if(!this->element)
{
this->cp=1;
this->element=new int[this->cp];
this->element[this->sz++]=element;
return;
}
if(this->sz==this->cp)
{
int *tmp,cp;
cp=this->cp*2;
this->cp=cp;
tmp=new int[this->cp];
memcpy(tmp,this->element,sizeof(int)*this->sz);
delete []this->element;
this->element=tmp;
}
this->element[this->sz++]=element;
}

void stk::push(int &&element)              // Move element
{
if(!this->element)
{
this->cp=1;
this->element=new int[this->cp];
this->element[this->sz++]=element;
return;
}
if(this->sz==this->cp)
{
int *tmp,cp;
cp=this->cp*2;
this->cp=cp;
tmp=new int[this->cp];
memcpy(tmp,this->element,sizeof(int)*this->sz);
delete []this->element;
this->element=tmp;
}
this->element[this->sz++]=element;
}

void stk::pop()                            // Remove top element
{
if(this->sz>0 || this->cp>sz)--this->sz;
}

// Assignment Operators
stk& stk::operator=(const stk&other)       // Copy Assignment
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
this->element=new int[this->cp];
memcpy(this->element,other.element,sizeof(int)*this->sz);
return *this;
}
if(this->cp<other.cp)
{
this->clear();
this->cp=other.cp;
this->element=new int[this->cp];
}
this->sz=other.sz;
memcpy(this->element,other.element,sizeof(int)*this->sz);
return *this;
}

stk& stk::operator=(stk&&other)            // Move Assignment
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
memcpy(this->element,other.element,sizeof(int)*this->sz);
other.clear();
other.element=nullptr;
other.sz=0;
other.cp=0;
}
return *this;
}

// Comparison
bool stk::operator==(const stk&other)const // Equality Comparison
{
return this->sz==other.sz;
}

bool stk::operator!=(const stk&other)const // Inequality Comparison
{
return this->sz!=other.sz;
}

bool stk::operator<(const stk&other)const  // Less-than Comparison
{
return this->sz<other.sz;
}

bool stk::operator<=(const stk&other)const // Less-than-equal-to Comparison
{
return this->sz<=other.sz;
}

bool stk::operator>(const stk&other)const  // Greater-than Comparison
{
return this->sz>other.sz;
}

bool stk::operator>=(const stk&other)const // Greater-than-equal-to Comparison
{
return this->sz>=other.sz;
}

int stk::operator<=>(const stk&other)const// Three-way Comparison (c++20)
{
return this->sz-other.sz;
}

void stk::clear()                          // Clear stack
{
if(!this->element)return;
while(!(this->empty()))this->pop();
delete []this->element;
this->element=nullptr;
this->sz=0;
this->cp=0;
}

void stk::reserve(size_t cp)          // Reserve Memory
{
if(this->cp<cp)
{
this->cp=cp;
this->element=new int[this->cp];
}
}

size_t stk::capacity()
{
return this->cp;
}

stk::stk_iterator stk::begin()
{
return stk_iterator(this,0);
}

stk::stk_iterator stk::end()
{
return stk_iterator(this,this->sz);
}

// iterators constructor 
stk::stk_iterator::stk_iterator()
{
this->_stk=nullptr;
this->index=0;
}

stk::stk_iterator::stk_iterator(stk* _stk,int index)
{
this->_stk=_stk;
this->index=index;
}

// Operator overloading
                  // Access operator
int& stk::stk_iterator::operator*()
{
return this->_stk->element[this->index];
}

int& stk::stk_iterator::operator->()                         // Access operator
{
return this->_stk->element[this->index];
}

void stk::stk_iterator::operator++()                                         // Prefix-Increament operator
{
if(this->index<0)return;
if(this->_stk)++this->index;
}

void stk::stk_iterator::operator++(int)                                      // postfix-Increament operator
{
if(this->index<0)return;
if(this->_stk)this->index++;
}

bool stk::stk_iterator::operator==(const stk_iterator&other)const            // iterator equality compare
{
return this->index==other.index;
}

bool stk::stk_iterator::operator!=(const stk_iterator&other)const            // iterator inequality compare
{
return this->index!=other.index;
}

int main()
{
cout<<"=== Create stack object ==="<<endl;
stk s1;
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
stk s2(s1);
cout<<"Size: "<<s2.size()<<endl;
cout<<"Top: "<<s2.top()<<endl;
cout<<"Capacity: "<<s2.capacity()<<endl;
cout<<"Empty: "<<s2.empty()<<endl;
auto it2=s2.begin();
auto ed2=s2.end();
for(;it2!=ed2;++it2)cout<<*it2<<endl;
cout<<"-------------"<<endl;
cout<<"==== Move Constructor ===="<<endl;
stk s3(move(s1));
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
stk s4;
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
stk s5;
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
return 0;
}


