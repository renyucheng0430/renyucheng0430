#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int n,a=0;
    string s[9];
    cin>>n;
    for (int j=0;j<n;j++)
    {
        for (int i=j+1;i>0;i/=2)
        {
            s[i]=to_string(i%2)[0];
        }
        size_t num=8;
        for (int i=0;i<8;i++)
        {
            if (s[i]==s[num-i-1])
            {
               a++;
            }
        }
        a-=num+1;
        s={};
    }
    cout<<a;
	return 0; 
}