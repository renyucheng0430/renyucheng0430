#include<bits/stdc++.h> 
using namespace std;
char zmb[27]="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
int main()
{
    string a,b,c,d;
    int n;
    cin>>a>>b>>c;
    n=(b[0]-a[0]+26)%26;
    for (size_t i=0;i<c.length();i++)
    {
        d+=zmb[(c[i]-'A'-n+26)%26];
    }
    cout<<d<<endl;
	return 0; 
}