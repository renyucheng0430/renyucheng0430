#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int a,b;
    cin>>a>>b;
    double d=0;
    for (int i=0;i<a;i++)
    {
        d=double(a/i);
        if (d>=b)
        {
            cout<<i;
        }
    }
	return 0; 
}