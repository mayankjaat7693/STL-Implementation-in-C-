#include<mystack.h>
#include<cstring>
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


