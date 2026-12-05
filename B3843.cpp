#include<bits/stdc++.h> 
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t,len;
    string s,s1;
    cin>>s;
    for (int i=0;i<s.size();i++)
    {
        s1="";
        len=0;
        for (int j=0;;j++)
        {
            if (s[j]!=',')
            {
                s1+=s[j];
            }
            else
            {
                len=s1.size();
                break;
            }
        }
        i+=len;
        bool flag=true;
        for (int j=0;j<len;j++)
        {
            flag=true;
            if (len<6 || len>12)
            {
                flag=false;
                break;
            }
            else if (s1[j]>='A'&&s1[j]<='Z')
            {
                continue;
            }
            else if (s1[j]>='a'&&s1[j]<='z')
            {
                continue;
            }
            else if (s1[j]>='0'&&s1[j]<='9')
            {
                continue;
            }
            else if ((s1[j]=='!'||s1[j]=='@') || (s1[j]=='#') || (s1[j]=='$'))
            {
                continue;
            }
            else
            {
                flag=false;
                break;
            }
        }
        if (flag)
        {
            cout<<s1<<endl;
        }
        else
        {
            continue;
        }
    }
	return 0; 
}