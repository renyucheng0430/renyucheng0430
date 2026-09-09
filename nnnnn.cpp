#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string a;
    int n;
    cin>>n;
    cin>>a;
    for (size_t i = 0; i < a.length(); i++)
    {
        if (a[i]<='Z' && a[i]>='A')
        {
            a[i]=a[i]+32;
        }
        else if (a[i]<='z' && a[i]>='a')
        {
            a[i]=a[i]-32;
        }
        else if(a[i]<='9' && a[i]>='0')
        {
            a[i]='*';
        }
    }
    cout<<a;
	return 0; 
}