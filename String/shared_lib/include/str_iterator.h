#ifndef __STR_ITERATOR__
#define __STR_ITERATOR__
#include<str.h>
#include<iostream>
#include<cstdint>
using namespace std;
class str;
class str_iterator
{
private :
str* _ptr;
size_t index;
public :
str_iterator();                       // defualt constructor
str_iterator(str *_ptr,int index); // parameterized constructor
str& operator*();              // Access operator
void operator++();             // Post Increament operator overloading
void operator++(int);          // Prefix Increament operator overloading
bool operator==(str_iterator &other);
bool operator!=(str_iterator &other);
};
#endif
