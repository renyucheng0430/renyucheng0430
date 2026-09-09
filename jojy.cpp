#include<bits/stdc++.h> 
using namespace std;
int main()
{
    vector<unsigned int> v;
    int n,z=0;
    cin>>n;
    for (int i=0;i<n;i++)
    {
        int x;
        cin>>x;
        v.push_back(x);
    }
    string s[9];
    s[8]='\0';
    for (int i=0;i<n;i++)
    {
        for (int j=0;j<8;j++)
        {
            if (j%2==1)
            {
                z++;
            }
        }
    }
    cout<<z;
	return 0; 
}