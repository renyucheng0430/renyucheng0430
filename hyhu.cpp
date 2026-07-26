#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int k,b=1,c=0;
    long long a=0;
    cin>>k;
    for (int i=0;i<k;i++)
    {
        c++;
        a+=b;
        if (c==b)
        {
            c=0;
            b++;
        }
    }
    cout<<a;
	return 0; 
}