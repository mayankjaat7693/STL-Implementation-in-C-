#include<iostream>
#include<cstdint>
#include<string.h>
using namespace std;

class str
{
private :
char *ptr;
size_t sz;
size_t cp;
public:
str();
str(const char *ptr);
str(string s);
str(const str&other);
str(str&&other);
~str();
str& operator=(const char *ptr);
str& operator=(string s);
str& operator=(const str&other);
str& operator=(str&&other);
bool operator==(const char *ptr);
bool operator!=(const char *ptr);
bool operator<=(const char *ptr);
bool operator<(const char *ptr);
bool operator>(const char *ptr);
bool operator>=(const char *ptr);
bool operator==(string s);
bool operator!=(string s);
bool operator<=(string s);
bool operator<(string s);
bool operator>(string s);
bool operator>=(string s);
bool operator==(const str&other);
bool operator!=(const str&other);
bool operator<=(const str&other);
bool operator<(const str&other);
bool operator>(const str&other);
bool operator>=(const str&other);
str operator+(const str&other);
str operator+(const char *ptr);
str operator+(string s);
char &operator[](size_t index);
size_t size();
size_t capacity();
char* c_str();
};

str::str()
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
}
str::str(const char *ptr)
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
if(ptr)
{
this->sz=strlen(ptr);
this->cp=this->sz+1;
this->ptr=new char[this->cp];
strcpy(this->ptr,ptr);
}
}
str::str(const str&other)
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
str::str(string s)
{
this->ptr=nullptr;
this->sz=0;
this->cp=0;
if(s.c_str())
{
this->sz=strlen(s.c_str());
this->cp=this->sz+1;
this->ptr=new char[this->cp];
strcpy(this->ptr,s.c_str());
}
}
str::str(str&&other)
{
this->ptr=other.ptr;
this->cp=other.cp;
this->sz=other.sz;
other.cp=0;
other.sz=0;
other.ptr=nullptr;
}
str::~str()
{
delete []this->ptr;
}
str& str::operator=(const char *ptr)
{
if(this->ptr==ptr)return *this;
if(!this->ptr && !ptr)return *this;
if(!this->ptr)
{
this->sz=strlen(ptr);
this->cp=this->sz+1;
this->ptr=new char[this->cp];
strcpy(this->ptr,ptr);
return *this;
}
if(!ptr)
{
this->ptr=nullptr;
this->sz=0;
return *this;
}
if(this->cp<strlen(ptr))
{
delete []this->ptr;
this->sz=strlen(ptr);
this->cp=this->sz+1;
this->ptr=new char[this->cp];
strcpy(this->ptr,ptr);
}
else
{
this->sz=strlen(ptr);
strcpy(this->ptr,ptr);
}
return *this;
}
str& str::operator=(string s)
{
if(this->ptr==s.c_str())return *this;
if(!this->ptr && !s.c_str())return *this;
if(!this->ptr)
{
this->sz=strlen(s.c_str());
this->cp=this->sz+1;
this->ptr=new char[this->cp];
strcpy(this->ptr,s.c_str());
return *this;
}
if(!s.c_str())
{
this->ptr=nullptr;
this->sz=0;
return *this;
}
if(this->cp<strlen(s.c_str()))
{
delete []this->ptr;
this->sz=strlen(s.c_str());
this->cp=this->sz+1;
this->ptr=new char[this->cp];
strcpy(this->ptr,s.c_str());
}
else
{
this->sz=strlen(s.c_str());
strcpy(this->ptr,s.c_str());
}
return *this;
}
str& str::operator=(const str&other)
{
if(this->ptr==other.ptr)return *this;
if(!this->ptr && !other.ptr)return *this;
if(!this->ptr)
{
this->sz=other.sz;
this->cp=other.cp;
this->ptr=new char[this->cp];
strcpy(this->ptr,other.ptr);
return *this;
}
if(!other.ptr)
{
this->ptr=nullptr;
this->sz=0;
return *this;
}
if(this->cp<other.cp)
{
delete []this->ptr;
this->cp=other.cp;
this->ptr=new char[this->cp];
}
this->sz=other.sz;
strcpy(this->ptr,other.ptr);
return *this;
}
str& str::operator=(str&&other)
{
if(this->ptr==other.ptr)return *this;
if(!this->ptr && !other.ptr)return *this;
if(!this->ptr)
{
this->ptr=other.ptr;
this->sz=other.sz;
this->cp=other.cp;
other.sz=0;
other.ptr=nullptr;
return *this;
}
if(!other.ptr)
{
this->ptr=nullptr;
this->sz=0;
return *this;
}
if(this->cp < other.cp)
{
delete []this->ptr;
this->cp=other.cp;
this->sz=other.sz;
this->ptr=other.ptr;
other.ptr=nullptr;
other.sz=0;
other.cp=0;
}
else
{
strcpy(this->ptr,other.ptr);
this->sz=other.sz;
delete  []other.ptr;
other.sz=0;
other.ptr=nullptr;
other.cp=0;
}
return *this;
}
bool str::operator==(const char *ptr)
{
return strcmp(this->ptr,ptr)==0;
}
bool str::operator!=(const char *ptr)
{
return strcmp(this->ptr,ptr)!=0;
}
bool str::operator<(const char *ptr)
{
return strcmp(this->ptr,ptr)<0;
}
bool str::operator<=(const char *ptr)
{
return strcmp(this->ptr,ptr)<=0;
}
bool str::operator>(const char *ptr)
{
return strcmp(this->ptr,ptr)>0;
}
bool str::operator>=(const char *ptr)
{
return strcmp(this->ptr,ptr)>=0;
}
bool str::operator==(string s)
{
return strcmp(this->ptr,s.c_str())==0;
}
bool str::operator!=(string s)
{
return strcmp(this->ptr,s.c_str())!=0;
}
bool str::operator<(string s)
{
return strcmp(this->ptr,s.c_str())<0;
}
bool str::operator<=(string s)
{
return strcmp(this->ptr,s.c_str())<=0;
}
bool str::operator>(string s)
{
return strcmp(this->ptr,s.c_str())>0;
}
bool str::operator>=(string s)
{
return strcmp(this->ptr,s.c_str())>=0;
}
bool str::operator==(const str&other)
{
return strcmp(this->ptr,other.ptr)==0;
}
bool str::operator!=(const str&other)
{
return strcmp(this->ptr,other.ptr)!=0;
}
bool str::operator<(const str&other)
{
return strcmp(this->ptr,other.ptr)<0;
}
bool str::operator<=(const str&other)
{
return strcmp(this->ptr,other.ptr)<=0;
}
bool str::operator>(const str&other)
{
return strcmp(this->ptr,other.ptr)>0;
}
bool str::operator>=(const str&other)
{
return strcmp(this->ptr,other.ptr)>=0;
}
str str::operator+(const char *ptr)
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
obj.sz=this->sz+strlen(ptr);
obj.cp=obj.sz+1;
obj.ptr=new char[obj.cp];
strcpy(obj.ptr,this->ptr);
strcat(obj.ptr,ptr);
return obj;
}
str str::operator+(const str&other)
{
str obj;
if(!this->ptr && !other.ptr)return obj;
if(!this->ptr)
{
obj=other;
return obj;
}
if(!other.ptr)
{
obj=*this;
return obj;
}
obj.sz=this->sz+other.sz;
obj.cp=obj.sz+1;
obj.ptr=new char[obj.cp];
strcpy(obj.ptr,this->ptr);
strcat(obj.ptr,other.ptr);
return obj;
}
str str::operator+(string s)
{
str obj;
if(!this->ptr && !s.c_str())return obj;
if(!this->ptr)
{
obj=s.c_str();
return obj;
}
if(!s.c_str())
{
obj=*this;
return obj;
}
obj.sz=this->sz+strlen(s.c_str());
obj.cp=obj.sz+1;
obj.ptr=new char[obj.cp];
strcpy(obj.ptr,this->ptr);
strcat(obj.ptr,s.c_str());
return obj;
}
char& str::operator[](size_t index)
{
if(index<0 && index>=this->sz)throw invalid_argument("out of bound index");
return this->ptr[index];
}
size_t str::size()
{
return this->sz;
}
size_t str::capacity()
{
return this->cp;
}
char* str::c_str()
{
return this->ptr;
}
ostream& operator<<(ostream&jj,str&mm)
{
char *k;
k=mm.c_str();
if(k)jj<<mm.c_str();
return jj;
}

int main()
{
str s1;
cout<<"====Create S1 Object===="<<endl;
cout<<"Size S1: "<<s1.size()<<endl;
cout<<"Capacity: "<<s1.capacity()<<endl;
cout<<"=========="<<endl;
s1="Mayank Jaat";
cout<<"====S1 Object assignment char *===="<<endl;
cout<<"Size S1: "<<s1.size()<<endl;
cout<<"Capacity: "<<s1.capacity()<<endl;
cout<<"First: "<<s1[0]<<endl;
cout<<"Last: "<<s1[10]<<endl;
cout<<s1<<endl;
cout<<"=========="<<endl;
str s2(s1);
cout<<"====Copy S1 -> S2 Object===="<<endl;
cout<<"Size S1: "<<s1.size()<<endl;
cout<<"Capacity S1: "<<s1.capacity()<<endl;
cout<<"Size S2: "<<s2.size()<<endl;
cout<<"Capacity S2: "<<s2.capacity()<<endl;
if(s1==s2)cout<<"S1 and S2 are equal"<<endl;
cout<<s2<<endl;
cout<<"=========="<<endl;
str s3="i love india";
cout<<"==== S3 Compare S2 Object===="<<endl;
cout<<"Size S3: "<<s3.size()<<endl;
cout<<"Capacity S3: "<<s3.capacity()<<endl;
cout<<"Size S2: "<<s2.size()<<endl;
cout<<"Capacity S2: "<<s2.capacity()<<endl;
if(s3==s2)cout<<"S3 and S2 are equal"<<endl;
else if(s3<s2)cout<<"S3 is less than S2"<<endl;
else if(s3>s2)cout<<"S3 is greater than S2"<<endl;
cout<<s3<<endl;
cout<<"=========="<<endl;
str s4(move(s1));
cout<<"====Move S1 -> S4 Object===="<<endl;
cout<<"Size S1: "<<s1.size()<<endl;
cout<<"Capacity S1: "<<s1.capacity()<<endl;
cout<<"Size S2: "<<s4.size()<<endl;
cout<<"Capacity S2: "<<s4.capacity()<<endl;
cout<<"First: "<<s4[0]<<endl<<"Last: "<<s4[10]<<endl;
if(s4==s2)cout<<"S4 and S2 are equal"<<endl;
cout<<s4<<endl;
cout<<"=========="<<endl;
str s5;
s5=s3;
cout<<"====Copy assignment S3 -> S4 Object===="<<endl;
cout<<"Size S3: "<<s3.size()<<endl;
cout<<"Capacity S3: "<<s3.capacity()<<endl;
cout<<"Size S5: "<<s5.size()<<endl;
cout<<"Capacity S5: "<<s5.capacity()<<endl;
cout<<"First: "<<s5[0]<<endl;
cout<<"Last: "<<s5[11]<<endl;
if(s3!=s2)cout<<"S3 and S2 are not equal"<<endl;
cout<<s5<<endl;
cout<<"=========="<<endl;
str s6;
s6=move(s4);
cout<<"====Move assignment S3 -> S4 Object===="<<endl;
cout<<"Size S4: "<<s4.size()<<endl;
cout<<"Capacity S4: "<<s4.capacity()<<endl;
cout<<"Size S6: "<<s6.size()<<endl;
cout<<"Capacity S6: "<<s6.capacity()<<endl;
cout<<"First: "<<s6[0]<<endl;
cout<<"Last: "<<s6[10]<<endl;
if(s6=="hello")cout<<"equal"<<endl;
else if(s6<"hello")cout<<"lessthan"<<endl;
else if(s6>"hello")cout<<"greaterthan"<<endl;
cout<<s6<<endl;
cout<<"=========="<<endl;
str s7=s6+s5;
cout<<"====S7= S6 + S5 ===="<<endl;
cout<<"Size S7: "<<s7.size()<<endl;
cout<<"Capacity7: "<<s7.capacity()<<endl;
cout<<"First: "<<s7[0]<<endl;
cout<<"Last: "<<s7[s7.size()-1]<<endl;
cout<<s7<<endl;
cout<<"=========="<<endl;
str s8=s7+"Hello world";
cout<<"==== S8 = S7 + \"hello world\" ===="<<endl;
cout<<"Size S8: "<<s8.size()<<endl;
cout<<"Capacity8: "<<s8.capacity()<<endl;
cout<<"First: "<<s8[0]<<endl;
cout<<"Last: "<<s8[s8.size()-1]<<endl;
cout<<s8<<endl;
cout<<"=========="<<endl;
return 0;
}

