#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string s;
    cin>>s;
    int ans = 0, flip = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        char cur = s[i] ^ flip;        
        if (cur == '0') {              
            ans++;
            flip ^= 1;                 
        }
    }
    cout << ans << endl;
	return 0; 
}