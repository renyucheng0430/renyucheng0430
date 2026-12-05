#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int n;
    cin>>n;
    string s;
    cin>>s;
    for (int i=0;i<n;i++)
    {
        if (s[i]>='A'&&s[i]<='Z')
        {
            s[i]=s[i]-'A'+'a';
        }
        else if (s[i]>='a'&&s[i]<='z')
        {
            s[i]=s[i]-'a'+'A';
        }
        else
        {
            s[i]='*';
        }
    }
    cout<<s<<endl;
	return 0; 
}