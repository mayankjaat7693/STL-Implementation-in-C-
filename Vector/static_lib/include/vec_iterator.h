#ifndef __VEC_ITERATOR__
#define __VEC_ITERATOR__
#include<vec.h>
#include<cstdint>
#include<iostream>
using namespace std;
class vec;
class vec_iterator
{
vec *_vec;
size_t index;
public :
vec_iterator();                          // Defualt Constructor
vec_iterator(vec* _vec,size_t index);    // Parameterized Constructor
int& operator*();                        // Element Access Operator
int& operator->();                       // Element Access Operator
void operator++();                       // prefix increament
void operator++(int);                    // Postfix increament
void operator--();                       // Prefix decreament
void operator--(int);                    // Postfix decreament
bool operator!=(vec_iterator &other);
bool operator==(vec_iterator &other);
};
#endif
