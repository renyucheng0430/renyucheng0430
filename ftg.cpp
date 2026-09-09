#include<bits/stdc++.h> 
using namespace std;
int main()
{
    vector<int> v;
    int n,a=INT_MIN,b=0,c=0;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        v.push_back(x);
    }
    for (int i=0;i<n;i++)
    {
        if (v[i]>a)
        {
            b=v[i];
            a=b;
            c+=a;
        }
        else 
        {
            b=a+1;
            a=b;
            c+=a;
        }
    }
    cout << c << endl;
    return 0;
}