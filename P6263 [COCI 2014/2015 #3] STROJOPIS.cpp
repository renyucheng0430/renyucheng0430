#include<bits/stdc++.h> 
using namespace std;
string s;
int main()
{
    int a=0,b=0,c=0,d=0,e=0,f=0,g=0,h=0;
    cin>>s;
    for (int i=0;i<s.size();i++)
    {
        if (s[i]=='1' || s[i]=='Q' || s[i]=='A' || s[i]=='Z')
        {
            a++;
        }
        else if (s[i]=='2' || s[i]=='W' || s[i]=='S' || s[i]=='X')
        {
            b++;
        }
        else if (s[i]=='3' || s[i]=='E' || s[i]=='D' || s[i]=='C')
        {
            c++;
        }
        else if (s[i]=='4' || s[i]=='R' || s[i]=='F' || s[i]=='V' || s[i]=='5' || s[i]=='T' || s[i]=='G' || s[i]=='B')
        {
            d++;
        }
        else if (s[i]=='6' || s[i]=='Y' || s[i]=='H' || s[i]=='N' || s[i]=='7' || s[i]=='U' || s[i]=='J' || s[i]=='M')
        {
            e++;
        }
        else if (s[i]=='8' || s[i]=='I' || s[i]=='K' || s[i]==',')
        {
            f++;
        }
        else if (s[i]=='9' || s[i]=='O' || s[i]=='L' || s[i]=='.')
        {
            g++;
        }
        else if (s[i]=='0' || s[i]=='P' || s[i]==';' || s[i]=='/' || s[i]=='-' || s[i]=='=' || s[i]=='[' || s[i]==']' || s[i]==47)
        {
            h++;
        }
    }
    cout<<a<<'\n'<<b<<'\n'<<c<<'\n'<<d<<'\n'<<e<<'\n'<<f<<'\n'<<g<<'\n'<<h<<'\n';
	return 0; 
}