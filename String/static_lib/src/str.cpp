#include<str.h>
#include<str_iterator.h>
str::str()                                 // Default constructor 
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
}

str::str(const char *ptr)                 // Parameterized constructor accept const char type 
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
if(ptr)
{
this->cp=strlen(ptr)+1;
this->sz=this->cp-1;
this->ptr=new char[this->cp];
strcpy(this->ptr,ptr);
}
}

str::str(const string s)                  // Paraneterized constructor accept const string type
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
if(s.c_str())
{
this->cp=strlen(s.c_str())+1;
this->sz=this->cp-1;
this->ptr=new char[this->cp];
strcpy(this->ptr,s.c_str());
}
}


str::str(char ch)                         // Parameterized constructor accept char type 
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
if(ch)
{
this->cp=2;
this->sz=1;
this->ptr=new char[this->cp];
this->ptr[0]=ch;
}
}

str::str(const str&other)                 // Copy constructor 
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
if(other.ptr)
{
this->cp=other.cp;
this->sz=other.sz;
this->ptr=new char[this->cp];
strcpy(this->ptr,other.ptr);
}
}

str::str(str&&other)                      // Move constructor
{
this->cp=other.cp;
this->sz=other.sz;
this->ptr=other.ptr;
other.ptr=nullptr;
other.sz=0;
other.cp=0;
}

// Destructor
str::~str()                               // Destructor
{
this->clear();
}

// Assignment Operators 
str& str::operator=(const str&other)      // Overloading copy assignment 
{
if(!this->ptr && !other.ptr)return *this;
if(this->ptr==other.ptr)return *this;
if(!this->ptr)
{
this->cp=other.cp;
this->sz=other.sz;
this->ptr=new char[this->cp];
strcpy(this->ptr,other.ptr);
return *this;
}
if(!other.ptr)
{
this->sz=0;
this->ptr[0]='\0';
return *this;
}
if(this->cp<other.cp)
{
delete []this->ptr;
this->cp=other.cp;
this->ptr=new char[this->cp];
}
strcpy(this->ptr,other.ptr);
this->sz=other.sz;
return *this;
}


str& str::operator=(str &&other)          // Overloading move assignment
{
if(!this->ptr && !other.ptr)return *this;
if(this->ptr==other.ptr)return *this;
if(!this->ptr)
{
this->cp=other.cp;
this->sz=other.sz;
this->ptr=other.ptr;
other.ptr=nullptr;
other.sz=0;
return *this;
}
if(!other.ptr)
{
this->ptr[0]='\0';
this->sz=0;
return *this;
}
if(this->cp<other.cp)
{
delete []this->ptr;
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new char[this->cp];
strcpy(this->ptr,other.ptr);
other.ptr=nullptr;
other.sz=0;
}
else
{
strcpy(this->ptr,other.ptr);
this->sz=other.sz;
delete []other.ptr;
other.sz=0;
other.ptr=nullptr;
}
return *this;
}

str& str::operator=(const char *ptr)         // Overloading C-string assignment
{
if(!this->ptr && !ptr)return *this;
if(this->ptr==ptr)return *this;
if(!this->ptr)
{
this->cp=strlen(ptr)+1;
this->sz=this->cp-1;
this->ptr=new char[this->cp];
strcpy(this->ptr,ptr);
return *this;
}
if(!ptr)
{
this->ptr[0]='\0';
this->sz=0;
return *this;
}
int len=strlen(ptr)+1;
if(this->cp<len)
{
delete []this->ptr;
this->cp=len;
this->ptr=new char[this->cp];
}
strcpy(this->ptr,ptr);
this->sz=len-1;
return *this;
}

str& str::operator=(char ch)          // Overloading single character assignment
{
if(!this->ptr)
{
this->cp=2;
this->ptr=new char[this->cp];
}
this->sz=1;
this->ptr[0]=ch;
return *this;
}

//Capacity Functions
size_t str::size()                        // Current length
{
return this->sz;
}

size_t str::length()                      // Current length
{
return this->sz;
}

size_t str::capacity()                    // Allocated cp
{
return this->cp;
}

bool str::empty()                         // Check empty
{
return this->sz==0;
}

void str::reserve(size_t cp)                       // Allocated cp
{
if(this->cp<cp)
{
char *ptr;
this->cp=cp;
ptr=new char[this->cp];
strcpy(ptr,this->ptr);
delete []this->ptr;
this->ptr=ptr;
}
}

void str::resize(size_t sz)                        // Change string sz
{
if(this->cp>sz)
{
this->sz=sz;
this->ptr[this->sz]='\0';
}
else
{
char *ptr;
this->cp=sz+1;
ptr=new char[this->cp];
strcpy(ptr,this->ptr);
delete []this->ptr;
this->ptr=ptr;
this->sz=sz;
}
}

size_t str::max_size()                    // Maximum supported sz
{
return this->sz;
}

//Element Access
char str::at(size_t index)                            // Bounds-checked access
{
if(index<0 || index>=this->sz)return (char)0;
return this->ptr[index];
}

char str::front()                         // First character
{
return this->ptr[0];
}

char str::back()
{
return this->ptr[this->sz-1];
}
                          // Last character
char str::data(size_t index)                          // Raw character pointer
{
return this->ptr[index];
}
char* str::c_str()                        // Null-terminated string
{
if(!this->ptr)return "";
return this->ptr;
}

//Modifiers
void str::clear()                         // Empty string
{
delete []this->ptr;
this->ptr=nullptr;
this->sz=0;
this->cp=0;
}

void str::push_back(char ch)              // Add character
{
if(!this->ptr)
{
this->cp=2;
this->ptr=new char[this->cp];
}
++this->sz;
this->ptr[this->sz-1]=ch;
}

char str::pop_back()                      // Remove last character
{
--this->sz;
return this->ptr[this->sz];
}

void str::append(const char *ptr)         // Add another string 
{
if(!this->ptr && !ptr)return;
if(!ptr)return;
if(!this->ptr)
{
this->cp=strlen(ptr)+1;
this->ptr=new char[this->cp];
strcpy(this->ptr,ptr);
this->sz=this->cp-1;
return;
}
int len=strlen(ptr)+strlen(this->ptr)+1;
if(this->cp<len)
{
this->cp=len;
char *pr;
ptr=new char[this->cp];
this->sz=len-1;
strcpy(pr,this->ptr);
strcat(pr,ptr);
delete []this->ptr;
this->ptr=pr;
}
else
{
this->sz=len-1;
strcat(this->ptr,ptr);
}
}

void str::append(const str &other)        // Add another string as object 
{
if(!this->ptr && !other.ptr)return;
if(!this->ptr)
{
this->cp=other.cp;
this->sz=other.sz;
this->ptr=new char[this->cp];
strcpy(this->ptr,other.ptr);
return;
}
if(!other.ptr)return;
int len=strlen(other.ptr)+this->sz+1;
if(this->cp<len)
{
this->cp=len;
char *ptr;
ptr=new char[this->cp];
strcpy(ptr,this->ptr);
delete []this->ptr;
this->ptr=ptr;
}
this->sz=len-1;
strcat(this->ptr,other.ptr);
}

str str::operator+(const char *ptr)      // Append string
{
str obj;
if(!this->ptr && !ptr)return obj;
if(!this->ptr)
{
obj=ptr;
return obj;
}
if(!ptr)
{
obj=*this;
return obj;
}
int len=this->sz+strlen(ptr)+1;
obj.cp=len;
obj.ptr=new char[obj.cp];
strcpy(obj.ptr,this->ptr);
strcat(obj.ptr,ptr);
obj.sz=len-1;
return obj;
}

str str::operator+(const str&other)      // Append string as object 
{
str obj;
if(!this->ptr && !other.ptr)return obj;
if(!other.ptr)
{
obj=*this;
return obj;
}
if(!this->ptr)
{
obj=other;
return *this;
}
int len=other.sz+this->sz+1;
obj.cp=len;
obj.sz=len-1;
obj.ptr=new char[obj.cp];
strcpy(obj.ptr,this->ptr);
strcat(obj.ptr,other.ptr);
return obj;
}

void str::insert(size_t index,char ch)    // Insert characters
{
if(index<0 || index>=this->sz)return;
this->ptr[index]=ch;
}

void str::insert(size_t index,const char *ptr) // Insert string 
{
if(index<0 || index>=this->sz)return;
if(!ptr)return;
int len=this->sz+strlen(ptr)+1;
if(this->cp<len)
{
char *p;
this->cp=len+1;
p=new char[this->cp];
strcpy(p,this->ptr);
delete []this->ptr;
this->ptr=p;
}
char *pr=this->ptr;
pr+=index;
strcpy(pr,ptr);
}

void str::insert(size_t index,const str&other) // Insert string as object 
{
if(index<0 || index>=this->sz)return;
if(!this->ptr && !other.ptr)return;
if(!other.ptr)return;
if(!this->ptr)return;
int len=this->sz+other.sz+1;
if(this->cp<len)
{
char *ptr;
this->cp=len;
ptr=new char[this->cp];
strcpy(ptr,this->ptr);
this->ptr=ptr;
}
char *pr;
pr=this->ptr;
pr+=index;
strcpy(pr,other.ptr);
}

void str::erase(size_t index)                  // Remove characters
{
if(this->sz<=index || index<0)return;
for(int i=index;i<this->sz-1;i++)this->ptr[i]=ptr[i+1];
--this->sz;
}

void str::replace(size_t index,char ch)  // Replace characters
{
if(index<0 || this->sz<=index)return;
this->ptr[index]=ch;
}

void str::swap(str&other)          // Exchange strings
{
if(!this->ptr && !other.ptr)return;
str obj;
obj=*this;
*this=other;
other=obj;
}

str str::substr(size_t start_at,size_t end_at) // Extract substring          
{
str obj;
obj.cp=end_at-start_at+1;
obj.sz=obj.cp-1;
obj.ptr=new char[obj.cp];
int j,i;
for(j=0,i=start_at;i<end_at;++i,++j)obj.ptr[j]=this->ptr[i];
return obj;
}

int str::compare(const char *ptr)              // Compare strings
{
return strcmp(this->ptr,ptr);
}

int str::compare(const str&other)              // Compare strings
{
return strcmp(this->ptr,other.ptr);
}

void str::copy(const char *ptr)                // Copy strings
{
*this=ptr;
}

void str::copy(const str&other)                // Copy string object
{
*this=other;
}
void str::copy(char ch)                        // Copy characters
{
*this=ch;
}
//iterators 
str_iterator str::begin()                      // First iterator
{
str_iterator obj(this,0);
return obj;
}

str_iterator str::end()                        // End iterator
{
str_iterator obj(this,this->sz);
return obj;
}

// Operator overloading 
char str::operator[](size_t index)
{
if(index<0 || index>=this->sz)return (char)0;
return this->ptr[index];
}

bool str::operator==(const char *ptr)
{
int result=strcmp(this->ptr,ptr);
return result==0;
}

bool str::operator==(const str&other)
{
int result=strcmp(this->ptr,other.ptr);
return result==0;
}

bool str::operator==(char ch)
{
int result=strcmp(this->ptr,(char*)ch);
return result==0;
}

bool str::operator<=(const char *ptr)
{
int result=strcmp(this->ptr,ptr);
return result<=0;
}

bool str::operator<=(const str&other)
{
int result=strcmp(this->ptr,other.ptr);
return result<=0;
}

bool str::operator<=(char ch)
{
int result=strcmp(this->ptr,(char*)ch);
return result<=0;
}

bool str::operator>=(const char *ptr)
{
int result=strcmp(this->ptr,ptr);
return result>=0;
}

bool str::operator>=(const str&other)
{
int result=strcmp(this->ptr,other.ptr);
return result>=0;
}

bool str::operator>=(char ch)
{
int result=strcmp(this->ptr,(char*)ch);
return result>=0;
}

bool str::operator>(const char *ptr)
{
int result=strcmp(this->ptr,ptr);
return result>0;
}

bool str::operator>(const str&other)
{
int result=strcmp(this->ptr,other.ptr);
return result>0;
}

bool str::operator>(char ch)
{
int result=strcmp(this->ptr,(char*)ch);
return result>0;
}

bool str::operator<(const char *ptr)
{
int result=strcmp(this->ptr,ptr);
return result<0;
}

bool str::operator<(const str&other)
{
int result=strcmp(this->ptr,other.ptr);
return result<0;
}

bool str::operator<(char ch)
{
int result=strcmp(this->ptr,(char*)ch);
return result<0;
}

bool str::operator!=(const char *ptr)
{
int result=strcmp(this->ptr,ptr);
return result!=0;
}

bool str::operator!=(const str&other)
{
int result=strcmp(this->ptr,other.ptr);
return result!=0;
}

bool str::operator!=(char ch)
{
int result=strcmp(this->ptr,(char*)ch);
return result!=0;
}

str& str::operator<<(const char *ptr)
{
if(!ptr)return *this;
if(!this->ptr)
{
this->cp=strlen(ptr)+1;
this->sz=this->cp-1;
this->ptr=new char[this->cp];
strcpy(this->ptr,ptr);
return *this;
}
int len=this->sz+strlen(ptr)+1;
if(this->cp<len)
{
this->cp=len;
char *ptr=new char[this->cp];
strcpy(ptr,this->ptr);
delete []this->ptr;
this->ptr;
}
this->sz=len-1;
strcat(this->ptr,ptr);
return *this;
}

str& str::operator<<(const str&other)
{
if(!other.ptr)return *this;
if(!this->ptr)
{
this->cp=other.cp;
this->sz=other.sz;
this->ptr=new char[this->cp];
strcpy(this->ptr,other.ptr);
return *this;
}
int len=this->sz+other.sz+1;
if(this->cp<len)
{
this->cp=len;
char *ptr=new char[this->cp];
strcpy(ptr,this->ptr);
delete []this->ptr;
this->ptr;
}
this->sz=len-1;
strcat(this->ptr,other.ptr);
return *this;
}

str& str::operator<<(char ch)
{
if(!this->ptr)
{
this->sz=1;
this->cp=2;
this->ptr=new char[this->cp];
this->ptr[0]=ch;
return *this;
}
int len=this->sz+2;
if(this->cp<len)
{
this->cp=len;
char *ptr=new char[this->cp];
strcpy(ptr,this->ptr);
delete []this->ptr;
this->ptr=ptr;
}
this->ptr[this->sz]=ch;
this->sz=len-1;
return *this;
}


