#include<bits/stdc++.h>
using namespace std;
int main()
{
	string s,s1[105];
	cin>>s;
	int i;
	for(i=0;i<s.size();i++){
		if(s[i]!=','){
			s1[i]+=s[i];
		}
		else if(s[i]==',')
		{
			cout<<s1[i]<<endl;
		}
	}
	cout<<s1[i]<endl;
	return 0; 
}
