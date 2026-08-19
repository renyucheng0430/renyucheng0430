#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int c,s,y;
    c=0;
    s=0;
    for(int i=0;i<12;i++)
    {
        cin>>y;
        s+=300-y;
        int z=s/100;
        c+=z*100;
        s=s%100;
        if (s<0)
        {
            cout<<"-"<<i+1;
            return 0;
        }
    }
	if (s>0)
	{
        s+=c+c*0.2;
		cout<<s;
	}
	return 0; 
}