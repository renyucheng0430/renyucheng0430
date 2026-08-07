#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int a,b,c,d;
    cin>>a>>b>>c>>d;
    int s=0,ss=0;
    s=(c-a)*60-a+d;
    ss=s/60;
    s=s%60;
    cout<<ss<<' '<<s;
	return 0; 
}