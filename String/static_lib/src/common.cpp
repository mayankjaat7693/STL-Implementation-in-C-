#include<common.h>
#include<str.h>
ostream& operator<<(ostream& jj,str&mm)
{
char *ss=mm.c_str();
if(ss)jj<<mm;
return jj;
}
