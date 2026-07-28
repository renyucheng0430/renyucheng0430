#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int a,b,c=INT_MAX;
    cin>>a>>b>>c;
    double d=0;
    for (int i=0;i*i<a;i++)
    {
        d=double(a/i);
        if (d>=b)
        {
            if(i<c)
            {
                c=i;
            }
        }
    }
    cout<<c<<endl;
	return 0; 
}