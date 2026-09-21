#include<bits/stdc++.h> 
using namespace std;
string a="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
int main()
{
    int n;
    cin>>n;
    for (int i=0;i<26;i++)
    {
        if (a[i]+n>'Z')
        {
            cout<<char(a[i]+n-26);
        }
        else
        {
            cout<<char(a[i]+n);
        }
    }
	return 0; 
}