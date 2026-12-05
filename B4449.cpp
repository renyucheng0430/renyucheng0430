#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int t;
    cin>>t;
    string s;
    bool flag=true;
    for(int i=0;i<t;i++)
    {
        cin>>s;
        if (s.size()<8)
        {
            continue;
        }
        for(int j=0;j<s.size();j++)
        {
            if (s[j]>='A'&&s[j]<='Z')
            {
                continue;
            }
            else if (s[j]>='a'&&s[j]<='z')
            {
                continue;
            }
            else if (s[j]>='0'&&s[j]<='9')
            {
                continue;
            }
            else if ((s[j]=='!'||s[j]=='@') || (s[j]=='#') || (s[j]=='$'))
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