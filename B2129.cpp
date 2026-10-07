#include<bits/stdc++.h> 
using namespace std;
int max(int a,int b,int c)
{
    if(a>b && a>c)
        return a;
    else if(b>a && b>c)
        return b;
    else
        return c;
}
int main()
{
    int a,b,c;
    double m;
    cin>>a>>b>>c;
    m=max(a,b,c)/(max(a+b,b,c)*max(a,b,b+c)*1.0)*1.0;
    cout<<fixed<<setprecision(3)<<m<<endl;
	return 0; 
}