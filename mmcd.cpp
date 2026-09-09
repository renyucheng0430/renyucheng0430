#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string s;
    int n;
    bool flag=false,flag1=false;
    vector<bool> v;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        v.push_back(false);
    }
    for(int i=0;i<n;i++)
    {
        cin>>s;
        if (s.length()>=8)
        {
            for(int j=0;j<s.length();j++)
            {
                if(s[j]>='A' && s[j]<='Z')
                {
                    flag=true;
                }
                if(s[j]>='0' && s[j]<='9')
                {
                    flag1=true;
                }
            }
            if(flag==true && flag1==true)
            {
                v[i]=true;
            }
        }
    }
    for(int i=0;i<n;i++)
    {
        if(v[i]==true)
        {
            cout<<"Y"<<endl;
        }
        else
        {
            cout<<"N"<<endl;
        }
    }return 0;
	return 0; 
}