#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string s;
    int ws=0;
    cin >> s;
    if (s[0]!='M' || s[1]!='D' || s[2]!='A')
    {
        cout<<"1 1 1 1 1"<<endl;
        return 0;
    }
    for (int i=7;i>3;i--)
    {
        if (s[i]>='0' && s[i]<='9')
        {
            ws=s[i]-'0';
            break;
        }
    }
    if (ws==1 || ws==9)
    {
        cout<<"1 0 0 0 0"<<endl;
    }
    else if (ws==2 || ws==8)
    {
        cout<<"0 1 0 0 0"<<endl;
    }
    else if (ws==3 || ws==7)
    {
        cout<<"0 0 1 0 0"<<endl;
    }
    else if (ws==4 || ws==6)
    {
        cout<<"0 0 0 1 0"<<endl;
    }
    else if (ws==5 || ws==0)
    {
        cout<<"0 0 0 0 1"<<endl;
    }
	return 0; 
}