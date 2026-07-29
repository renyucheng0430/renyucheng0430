#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int n=1,k;
    double z,d;
    cin>>k;
    for (int i=1;i<=100;i++)
    {
        for (int j=2;j<n+1;j++)
        {
            z=double(n);
            z+=double(1/j);
        }
        if (z>=k)
        {
            cout<<n;
            goto end;
        }
        n++;
    }
    end:
	return 0; 
}