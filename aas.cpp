#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int a,b;
    int aa=0,bb=0;
    cin>>a>>b;
    for (int i=3;i>=1;i--)
    {
        aa*=10;
        bb*=10;
        aa+=a%10;
        a/=10;
        bb+=b%10;
        b/=10;
    }
    cout<<max(aa,bb);
	return 0; 
}