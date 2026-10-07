#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n,a,b,c,d,e;
    cin>>n;
    cin>>a>>b;
    c=(n/a)*(n/a)==n?(n/a)*b:(n/a+1)*(b-3);
    cin>>a>>b;
    d=(n/a)*(n/a)==n?(n/a)*b:(n/a+1)*(b-3);
    cin>>a>>b;
    e=(n/a)*(n/a)==n?(n/a)*b:(n/a+1)*(b-3);
    cout<<max(max(c,d),e);
	return 0; 
}