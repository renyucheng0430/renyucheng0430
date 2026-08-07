#include<bits/stdc++.h> 
using namespace std;
bool arr[100];
string a,b,c,d;
int main()
{
    int t;
    cin>>t;
    for(int i=0;i<t;i++)
    {
        cin>>a>>b>>c>>d;
        if (a[0]=='y' && b[0]=='y' && c=="ding" && d=="zhen")
        {
            arr[i]=true;
        }
        else
        {
            arr[i]=false;
        }
    }
    for (int i=0;i<t;i++)
    {
        if (arr[i])
        {
            cout<<"YES"<<endl;
        }
        else
        {
            cout<<"NO"<<endl;
        }
    }
	return 0; 
}