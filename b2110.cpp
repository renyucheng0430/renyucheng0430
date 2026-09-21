#include<bits/stdc++.h> 
using namespace std;
bool jinchuxianyicidezifu(string s,char a)
{
    int n=s.size();
    bool flag=false;
    for (int i=0;i<n;i++)
    {
       if (s[i]==a && !flag)
       {
           flag=true;
       }
       else if (s[i]==a && flag)
       {
           return false;
       }
    }
    return true;
}
int main()
{
    string s;
    cin>>s;
    for (int i=0;i<s.size();i++)
    {
        if (jinchuxianyicidezifu(s,s[i]))
        {
            cout<<s[i]<<endl;
            return 0;
        }
    }
    cout<<"no"<<endl;
	return 0; 
}