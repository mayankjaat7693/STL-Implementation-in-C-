#ifndef _STR_
#define _STR_
#include<string.h>
#include<cstdint>
#include<iostream>
#include<string>
using namespace std;
class str_iterator;
class str
{
private :
char *ptr;
size_t sz;
size_t cp;
public :
// Constructor 
str();                                // Default constructor 
str(const char *ptr);                 // Parameterized constructor accept const char type 
str(const string s);                  // Paraneterized constructor accept const string type
str(char ch);                         // Parameterized constructor accept char type 
str(const str&other);                 // Copy constructor 
str(str&&other);                      // Move constructor

// Destructor
~str();                               // Destructor

// Assignment Operators 
str& operator=(const str&other);      // Overloading copy assignment 
str& operator=(str &&other);          // Overloading move assignment
str& operator=(const char *);         // Overloading C-string assignment
str& operator=(char ch);              // Overloading single character assignment

//Capacity Functions
size_t size();                        // Current length
size_t length();                      // Current length
size_t capacity();                    // Allocated cp
bool empty();                         // Check empty
void reserve(size_t cp);                       // Allocated cp
void resize(size_t sz);                        // Change string sz
size_t max_size();                    // Maximum supported sz

//Element Access
char at(size_t index);                            // Bounds-checked access
char front();                         // First character
char back();                          // Last character
char data(size_t index);                          // Raw character pointer
char* c_str();                        // Null-terminated string

//Modifiers
void clear();                         // Empty string
void push_back(char ch);              // Add character
char pop_back();                      // Remove last character
void append(const char *ptr);         // Add another string 
void append(const str &other);        // Add another string as object 
str operator+(const char *ptr);      // Append string
str operator+(const str&other);      // Append string as object 
void insert(size_t index,char ch);    // Insert characters
void insert(size_t index,const char *ptr); // Insert string 
void insert(size_t index,const str&other); // Insert string as object 
void erase(size_t index);                  // Remove characters
void erase(size_t start_at_index,size_t end_at_index); // remove string 
void replace(size_t index,char ch);  // Replace characters
void swap(str&other);          // Exchange strings

// String Operations
str substr(size_t start_at,size_t end_at); // Extract substring          
int compare(const char *ptr);              // Compare strings
int compare(const str&other);              // Compare strings
void copy(const char *ptr);                // Copy strings
void copy(const str&other);                // Copy string object
void copy(char ch);                        // Copy characters

//iterators 
str_iterator begin();                      // First iterator
str_iterator end();                        // End iterator

// Operator overloading 
char operator[](size_t index);
bool operator==(const char *ptr);
bool operator==(const str&other);
bool operator==(char ch);
bool operator<=(const char *ptr);
bool operator<=(const str&other);
bool operator<=(char ch);
bool operator>=(const char *ptr);
bool operator>=(const str&other);
bool operator>=(char ch);
bool operator>(const char *ptr);
bool operator>(const str&other);
bool operator>(char ch);
bool operator<(const char *ptr);
bool operator<(const str&other);
bool operator<(char ch);
bool operator!=(const char *ptr);
bool operator!=(const str&other);
bool operator!=(char ch);
str& operator<<(const char *ptr);
str& operator<<(const str&other);
str& operator<<(char ch);
};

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

ostream& operator<<(ostream& jj,str&mm);

#endif
