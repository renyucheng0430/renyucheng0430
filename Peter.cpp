#include<bits/stdc++.h> 
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n,k,z,d;
    cin>>n>>k;
    z=0;
    for (;n<=0 && d<k;)
    {
        if (n>0)
        {
            n--;
            z++;
            d++;
        }
        if (d==k)
        {
            d=0;
            z++;    
        }
    }
    cout<<z<<endl;
	return 0; 
}