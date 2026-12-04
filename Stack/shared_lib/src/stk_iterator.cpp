#include<mystack.h>
#include<stk_iterator.h>

// iterators constructor 
stk_iterator::stk_iterator()
{
this->_stk=nullptr;
this->index=0;
}

stk_iterator::stk_iterator(stk* _stk,int index)
{
this->_stk=_stk;
this->index=index;
}

// Operator overloading
                  // Access operator
int& stk_iterator::operator*()
{
return this->_stk->element[this->index];
}

int& stk_iterator::operator->()                         // Access operator
{
return this->_stk->element[this->index];
}

void stk_iterator::operator++()                                         // Prefix-Increament operator
{
if(this->index<0)return;
if(this->_stk)++this->index;
}

void stk_iterator::operator++(int)                                      // postfix-Increament operator
{
if(this->index<0)return;
if(this->_stk)this->index++;
}

bool stk_iterator::operator==(const stk_iterator&other)const            // iterator equality compare
{
return this->index==other.index;
}

bool stk_iterator::operator!=(const stk_iterator&other)const            // iterator inequality compare
{
return this->index!=other.index;
}


