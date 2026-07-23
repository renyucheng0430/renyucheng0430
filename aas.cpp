#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string a,b;
    int aa=0,bb=0;
    cin>>a>>b;
    for (int i=2;i>=0;i--)
    {
        aa+=(a[i]-'0')*10*(i);
        bb+=(b[i]-'0')*10*(i);
    }
    cout<<max(aa,bb);
	return 0; 
}