#include<str.h>
#include<str_iterator.h>
str_iterator::str_iterator()                       // defualt constructor
{
this->_ptr=nullptr;
this->index=0;
}

str_iterator::str_iterator(str *_ptr,int index) // parameterized constructor
{
this->_ptr=_ptr;
this->index=index;
}

str& str_iterator::operator*()              // Access operator
{
return this->_ptr[index];
}
void str_iterator::operator++()             // Post Increament operator overloading
{
this->index++;
}

void str_iterator::operator++(int)          // Prefix Increament operator overloading
{
++this->index;
}

bool str_iterator::operator==(str_iterator &other)
{
return this->index==other.index;
}

bool str_iterator::operator!=(str_iterator &other)
{
return this->index!=other.index;
}
