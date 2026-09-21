#include<bits/stdc++.h> 
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int n,z;
    cin>>n>>s;
    for (int i=0;i<n;i++)
    {
        if (s[i]<='z' && s[i]>='a')
        {
            z+=s[i]-'a'+1;
        }
        else if (s[i]<='Z' && s[i]>='A')
        {
            z-=s[i];
        }
    }
    cout<<z<<endl;
	return 0; 
}