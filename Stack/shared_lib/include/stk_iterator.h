#ifndef __STK_ITERATOR__
#define __STK_ITERATOR__
#include<mystack.h>
#include<iostream>
using namespace std;

class stk;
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
#endif
