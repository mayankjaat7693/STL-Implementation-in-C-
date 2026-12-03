#include<vec.h>
vec_iterator::vec_iterator()                          // Defualt Constructor
{
this->_vec=nullptr;
this->index=0;
}

vec_iterator::vec_iterator(vec* _vec,size_t index)    // Parameterized Constructor
{
this->_vec=_vec;
this->index=index;
}

int& vec_iterator::operator*()                        // Element Access Operator
{
return (*(this->_vec))[this->index];
}

int& vec_iterator::operator->()                       // Element Access Operator
{
return (*(this->_vec))[this->index];
}

void vec_iterator::operator++()                       // prefix increament
{
if(this->index<this->_vec->size())++this->index;
}

void vec_iterator::operator++(int)                    // Postfix increament
{
if(this->index<this->_vec->size())this->index++;
}

void vec_iterator::operator--()                       // Prefix decreament
{
if(this->index>0)
{
if(this->index<this->_vec->size())--this->index;
}
}

void vec_iterator::operator--(int)                    // Postfix decreament
{
if(this->index>0)
{
if(this->index<this->_vec->size())this->index--;
}
}

bool vec_iterator::operator!=(vec_iterator &other)
{
return this->index!=other.index;
}
    
bool vec_iterator::operator==(vec_iterator &other)
{
return this->index==other.index;
}


