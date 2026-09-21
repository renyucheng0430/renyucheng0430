#include<bits/stdc++.h> 
using namespace std;
bool is_palindrome(string s)
{
    int l=0,r=s.size()-1;
    while(l<r)
    {
        if(s[l]!=s[r])
            return false;
        l++;
        r--;
    }
    return true;
}
int main()
{
    string s,Maximum_palindrome;
    int n;
    cin>>n;
    for (size_t i = 0; i < n; i++)
    {
        cin>>s;
        if(is_palindrome(s))
        {
            if(s.size()>Maximum_palindrome.size())
                Maximum_palindrome=s;//可能逻辑错误
            else if(s.size()==Maximum_palindrome.size())
            {
                if(s>Maximum_palindrome)
                    Maximum_palindrome=s;
            }
        }
    }
    cout<<Maximum_palindrome<<endl;
	return 0; 
}