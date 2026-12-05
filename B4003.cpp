#include<bits/stdc++.h> 
using namespace std;
int main()
{
	string s="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int n;
	cin>>n;
	if (n%26==0)
	{
		cout<<s;
		return 0;
	}
	for (int i=0;i<26;i++)
	{
		if (s[i]+n<='Z')
		{
			cout<<(char)(s[i]+n);
		}
		else
		{
			cout<<(char)(s[0]+(n+i)%26);
		}
	}
	return 0; 
}