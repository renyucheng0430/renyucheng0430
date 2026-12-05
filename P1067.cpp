#include<bits/stdc++.h> 
using namespace std;
int arr[105];
string pppppppppppp(int n, int a[]) {
    stringstream ss;
    bool first = true;
    for (int i = n; i >= 0; i--) {
        if (a[i] == 0) continue;
        if (!first) ss << (a[i] > 0 ? "+" : "-");
        else if (a[i] < 0) ss << "-";
        first = false;
        int v = abs(a[i]);
        if (v != 1 || i == 0) ss << v;
        if (i >= 2) ss << "x^" << i;
        else if (i == 1) ss << "x";
    }
    return ss.str();   
}
int main()
{
    int n;
    cin>>n;
    for (int i=n;i>=0;i--)
    {
        cin>>arr[i];
    }
    cout<<pppppppppppp(n,arr)<<endl;
	return 0; 
}