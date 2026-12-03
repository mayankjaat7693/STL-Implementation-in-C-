#ifndef _VEC_
#define _VEC_
#include<cstring>
#include<iostream>
#include<cstdint>
using namespace std;
class vec_iterator;
class vec
{
private:
int *value;
size_t cp;
size_t sz;
int faltu;
public :

// Constructors
vec();                                    // Defualt Constructor
vec(int value);                           // Parameterized Constructor
vec(size_t sz);                           // Parameterized Constructor
vec(initializer_list<int>list);           // Parameterized Constructor
vec(size_t sz,int value);                 // Parameterized Constructor
vec(const vec&other);                     // Copy Constructor
vec(vec&&other);                          // Move Constructor

// Destructor
~vec();                                   // Destructor

// Assignment Operator
vec& operator=(const vec&other);            // Copy Assignment Operator
vec& operator=(vec&&other);                 // Move Assignment Operator
vec& operator=(initializer_list<int>list);  // Initializer List Assignment Operator

// Capacity Functions
size_t size();                          // Size of vector
size_t capacity();                      // Capacity of vector
size_t max_size();                      // Maxsize of vector
bool empty();                           // Is vector empty or not 
void reserve(size_t cp);                // Reserve capacity
void resize(size_t sz);                 // resize 

// Element Access Function 
int& operator[](size_t index);         // Access element at index
int&  at(size_t index);                // Access element at index
int& front();                          // Access front of vector
int& back();                           // Access back of vector

// Modifiers Functions
void assign(size_t sz,int value);       // Assign value
void assign(initializer_list<int>list);// Assign Initializer List
void push_back(int value);              // value push on back 
void pop_back();                       // value pop on back

void clear();                                // Clear vector  
void swap(vec&other);                  // Swap vectors

// Iterator Functions
vec_iterator begin();
vec_iterator end();

// Operator Overloading
bool operator==(const vec&other);
bool operator<=(const vec&other);
bool operator<(const vec&other);
bool operator>=(const vec&other);
bool operator>(const vec&other);
bool operator!=(const vec&other);

// Non-Member Functions
void swap(vec&other1 ,vec&other2);
void copy(vec&other);
void erase(size_t index);
};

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
