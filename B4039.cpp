#include<bits/stdc++.h> 
using namespace std;
bool hy(string aaa)
{
	string ss=aaa;
	reverse(aaa.begin(),aaa.end());
	if (aaa==ss)
	{
		return true;
	}
	return false;
}
int main()
{
    int n;
    cin>>n;
    string s,b,c;
    for(int i=0;i<n;i++)
    {
        cin>>s;
        if (hy(s))
		{
			for(int j=1;j<=s.size();j++){
				b=s;
				c=s;
				b.substr(0,j);
				c.substr(j+1,c.size()-1);
				if(hy(b)&&hy(c)){
					cout<<"Yes\n";
					break;
				}
			}
		}
    }
	return 0; 
}
