#include<vec.h>
#include<vec_iterator.h>
// Constructors
vec::vec()                                    // Defualt Constructor
{
this->value=nullptr;
this->sz=0;
this->cp=0;
}

vec::vec(int value)                        // Parameterized Constructor
{
this->sz=1;
this->cp=1;
this->value=new int[this->cp];
*(this->value)=value;
}

vec::vec(size_t sz)                           // Parameterized Constructor
{
this->sz=sz;
this->cp=sz;
this->value=new int[this->cp];
}

vec::vec(initializer_list<int>list)           // Parameterized Constructor
{
this->cp=list.size();
this->sz=this->cp;
this->value=new int[this->cp];
int i=0;
for(auto n:list)
{
this->value[i]=n;
++i;
}
}

vec::vec(size_t sz,int value)                 // Parameterized Constructor
{
this->sz=sz;
this->cp=sz;
this->value=new int[this->cp];
for(int i=0;i<this->sz;++i)this->value[i]=value;
}

vec::vec(const vec&other)                     // Copy Constructor
{
this->sz=0;
this->cp=0;
this->value=nullptr;
if(other.value)
{
this->sz=other.sz;
this->cp=other.sz;
this->value=new int[this->cp];
memcpy(this->value,other.value,sizeof(int)*this->sz);
}
}

vec::vec(vec&&other)                          // Move Constructor
{
this->sz=other.sz;
this->cp=other.cp;
this->value=other.value;
other.value=nullptr;
other.sz=0;
other.cp=0;
}

// Destructor
vec::~vec()                                   // Destructor
{
delete []this->value;
}

// Assignment Operator
vec& vec::operator=(const vec&other)            // Copy Assignment Operator
{
if(!this->value && !other.value)return *this;
if(this->value==other.value)return *this;
if(!this->value)
{
this->sz=other.sz;
this->cp=other.cp;
this->value=new int[this->cp];
memcpy(this->value,other.value,sizeof(int)*this->sz);
return *this;
}
if(!other.value)
{
this->sz=0;
this->value=nullptr;
return *this;
}
if(this->cp<other.cp)
{
delete []this->value;
this->cp=other.cp;
this->value=new int[this->cp];
}
this->sz=other.sz;
memcpy(this->value,other.value,sizeof(int)*this->sz);
return *this;
}

vec& vec::operator=(vec&&other)                 // Move Assignment Operator
{
if(!this->value && !other.value)return *this;
if(this->value==other.value)
{
other.value=nullptr;
other.sz=0;
other.cp=0;
return *this;
}
if(!this->value)
{
this->sz=other.sz;
this->cp=other.cp;
this->value=other.value;
other.value=nullptr;
other.sz=0;
other.cp=0;
return *this;
}
if(!other.value)
{
this->sz=0;
this->value=nullptr;
return *this;
}
if(this->cp<other.cp)
{
delete []this->value;
this->sz=other.sz;
this->cp=other.cp;
this->value=new int[this->cp];
memcpy(this->value,other.value,sizeof(int)*this->sz);
other.value=nullptr;
other.sz=0;
}
else
{
this->sz=other.sz;
memcpy(this->value,other.value,sizeof(int)*this->sz);
delete []other.value;
other.value=nullptr;
other.sz=0;
}
return *this;
}

vec& vec::operator=(initializer_list<int>list)  // Initializer List Assignment Operator
{
if(!this->value && list.size()<=0)return *this;
if(list.size()<=0)
{
this->sz=0;
this->value=nullptr;
return *this;
}
if(!this->value)
{
this->cp=list.size();
this->sz=this->cp;
this->value=new int[this->cp];
int i=0;
for(auto n:list)
{
this->value[i]=n;
++i;
}
return *this;
}
if(this->cp<list.size())
{
delete []this->value;
this->cp=list.size();
this->sz=this->cp;
this->value=new int[this->cp];
int i=0;
for(auto n:list)
{
this->value[i]=n;
++i;
}
}
else
{
this->sz=list.size();
int i=0;
for(auto n:list)
{
this->value[i]=n;
++i;
}
}
return *this;
}

// Capacity Functions
size_t vec::size()                          // Size of vector
{
return this->sz;
}

size_t vec::capacity()                      // Capacity of vector
{
return this->cp;
}

size_t vec::max_size()                      // Maxsize of vector
{
return this->sz;
}

bool vec::empty()                           // Is vector empty or not 
{
return this->sz==0;
}

void vec::reserve(size_t cp)                // Reserve capacity
{
if(!this->value)
{
this->cp=cp;
this->value=new int[this->cp];
return;
}
if(this->cp>cp)return;
this->cp=cp;
this->value=new int[this->cp];
}

void vec::resize(size_t sz)                 // resize 
{
if(!this->value)return;
if(this->cp>sz)
{
this->sz=sz;
}
this->cp=this->sz=sz;
this->value=new int[this->cp];
}
// Element Access Function 
int& vec::operator[](size_t index)         // Access element at index
{
if(index<0 || index>=this->sz)return faltu;
return this->value[index];
}

int&  vec::at(size_t index)                // Access element at index
{
if(index<0 || index>=this->sz)return faltu;
return this->value[index];
}

int& vec::front()                          // Access front of vector
{
return this->value[0];
}

int& vec::back()                           // Access back of vector
{
return this->value[this->sz-1];
}

// Modifiers Functions
void vec::assign(size_t sz,int value)       // Assign value
{
if(sz<0 || sz>=this->sz)return;
if(!this->value)return;
this->value[sz]=value;
}

void vec::assign(initializer_list<int>list)// Assign Initializer List
{
if(list.size()<=0)return;
if(!this->value)return;
if(this->cp<list.size())
{
delete []this->value;
this->cp=list.size();
this->value=new int[this->cp];
}
this->sz=list.size();
int i=0;
for(auto n:list)
{
this->value[i]=n;
++i;
}
}

void vec::push_back(int value)              // value push on back 
{
if(!this->value)
{
this->cp=1;
this->value=new int[this->cp];
this->value[this->sz++]=value;
return;
}
if(this->sz==this->cp)
{
size_t cp=this->cp*2;
int *ptr;
ptr=new int[cp];
memcpy(ptr,this->value,sizeof(int)*this->sz);
delete[]this->value;
this->cp=cp;
this->value=ptr;
this->value[this->sz++]=value;
return;
}
else
{
this->value[this->sz++]=value;
}
}

void vec::pop_back()                       // value pop on back
{
if(!this->value)return;
if(this->sz<0)return;
if(this->sz>0)--this->sz;
}

void vec::clear()                                // Clear vector  
{
if(!this->value)return;
if(this->sz<=0)return;
this->sz=0;
}

void vec::swap(vec&other)                  // Swap vectors
{
vec obj;
obj=*this;
*this=other;
other=obj;
}

// Iterator Functions
vec_iterator vec::begin()
{
return vec_iterator(this,0);
}

vec_iterator vec::end()
{
return vec_iterator(this,this->sz);
}

// Operator Overloading
bool vec::operator==(const vec&other)
{
return this->sz==other.sz;
}

bool vec::operator<=(const vec&other)
{
return this->sz<=other.sz;
}

bool vec::operator<(const vec&other)
{
return this->sz<other.sz;
}

bool vec::operator>=(const vec&other)
{
return this->sz>=other.sz;
}

bool vec::operator>(const vec&other)
{
return this->sz>other.sz;
}

bool vec::operator!=(const vec&other)
{
return this->sz!=other.sz;
}

// Non-Member Functions
void vec::swap(vec&other1 ,vec&other2)
{
vec obj;
obj=other1;
other1=other2;
other2=obj;
}

void vec::copy(vec&other)
{
*(this)=other;
}

void vec::erase(size_t index)
{
if(index<0 || this->sz<=index)return;
for(int i=index;i<this->sz-2;++i)this->value[i]=this->value[i+1];
}
