#include<myset.h>
#include<iostream>
using namespace std;

int main()
{
cout<<"==== Create List object ===="<<endl;
avl_set l1;
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
cout<<"level oreder: "<<endl;
l1.level_order_traversal();
cout<<"----------------------"<<endl;
cout<<"==== Insert data ===="<<endl;
l1.insert(10);
l1.insert(11);
l1.insert(12);
l1.insert(8);
l1.insert(7);
l1.insert(10);
l1.insert(15);
l1.insert(13);
l1.insert(9);
cout<<"Size: "<<l1.size()<<endl;
cout<<"Empty: "<<l1.empty()<<endl;
for(auto n:l1)cout<<n<<endl;
cout<<"level oreder: "<<endl;
l1.level_order_traversal();
cout<<"----------------------"<<endl;

return 0;
}
