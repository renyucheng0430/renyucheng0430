#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string a,b;
    int aa=0,bb=0;
    cin>>a>>b;
    for (int i=0;i<3;i++)
    {
        aa+=a[i]-'0';
        bb+=b[i]-'0';
    }
    cout<<max(aa,bb);
	return 0; 
}