#include<bits/stdc++.h> 
using namespace std;
bool String_validity(string s)
{
    bool a=false;
    for (int i=0;i<s.length();i++)
    {
        if (s[i]=='(')
        {
           for (int j=i+1;j<s.length();j++)
           {
               if (s[j]==')')
               {
                   a=true;
                   break;
               }
               else
               {
                    a=false;
                    continue;
               }
           }
        }
        else if (s[i]=='{')
        {
            for (int j=i+1;j<s.length();j++)
           {
               if (s[j]=='}')
               {
                    a=true;
                   break;
               }
               else 
               {
                    a=false;
                    continue;
               }
           }
        }
        else if (s[i]=='[')
        {
            for (int j=i+1;j<s.length();j++)
           {
               if (s[j]==']')
               {
                   a=true;
                   break;
               }
               else
               {
                    a=false;
                    continue;
               }
           }
        }
    }
    return a;
}
int main()
{
    int t;
    cin >> t;
    vector<bool> v;
    for (int i=0;i<t;i++)
    {
        string s;
        cin >> s;
        if (String_validity(s))
        {
            v.push_back(true);
        }
        else
        {
            v.push_back(false);
        }
    }
    for (bool b : v)
    {
        if (b)
        {
            cout << "YES" << endl;
        }
        else
        {
            cout << "NO" << endl;
        }
    }
	return 0; 
}//用栈实现（先不做）