#include<bits/stdc++.h> 
using namespace std;
int yin(int a)
{
    int s=0;
    for (int i=1;i<a;i++)
    {
        if (a%i==0)
        {
            s+=i;
        }
    }
    return s;
}
int main()
{
    int s;
    cin>>s;
    for (int i = s; ; i++)
    {
        int b=yin(i);
        if (i!=b && yin(b)==i)
        {
            cout<<i<<' '<<b;
            break;
        }
    }
	return 0; 
}