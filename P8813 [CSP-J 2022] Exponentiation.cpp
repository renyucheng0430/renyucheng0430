#include<bits/stdc++.h> 
using namespace std;
int main()
{
    long long a,b,s=1;
    cin >> a >> b;
    for (size_t i=1;i<=b;i++)
    {
        s*=a;
        if (s >1000000000)
        {
            cout<<-1;
            return 0;
        }
    }
    cout<<s;
	return 0; 
}