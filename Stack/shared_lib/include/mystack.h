#ifndef __MYSTACK__
#define __MYSTACK__
#include<iostream>
#include<cstdint>
#include<stk_iterator.h>
using namespace std;

class stk_iterator;
class stk
{
private :
size_t cp;
size_t sz;
int *element;
int err;
public :
// Constructor 
stk();                                  // Defualt constructor
stk(const stk&other);                   // Copy constructor
stk(stk&&other);                        // Move constructor
stk(size_t cp);                         // Parameterized constructor

// Destructor
~stk();

// Element Access
int& top();                            // Top element access
int top()const;                        // Read-only top access

// Capacity Functions
bool empty();                          // Check stack empty
size_t size();                         // Number of elements
size_t capacity();                     // Capacity

// Modifiers
void push(const int&element);          // Add element
void push(int &&element);              // Move element
void pop();                            // Remove top element


// Assignment Operators
stk& operator=(const stk&other);       // Copy Assignment
stk& operator=(stk&&other);            // Move Assignment

// Comparison
bool operator==(const stk&other)const; // Equality Comparison
bool operator!=(const stk&other)const; // Inequality Comparison
bool operator<(const stk&other)const;  // Less-than Comparison
bool operator<=(const stk&other)const; // Less-than-equal-to Comparison
bool operator>(const stk&other)const;  // Greater-than Comparison
bool operator>=(const stk&other)const; // Greater-than-equal-to Comparison
int operator<=>(const stk&other)const;// Three-way Comparison (c++20)

// iterator
stk_iterator begin();              // Iterator begin
stk_iterator end();                // Iterator end

void clear();                     // Clear stack
void reserve(size_t cp);          // Reserve Memory
friend class stk_iterator;
};

#endif
