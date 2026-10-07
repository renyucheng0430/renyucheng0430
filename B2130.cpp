#include<bits/stdc++.h> 
using namespace std;
int calculate(string s)
{
    s.erase(remove_if(s.begin(), s.end(), [](unsigned char c) {
        return isspace(c);
    }), s.end());

    size_t op = s.find_first_of("+-*/%", 1);
    int left = stoi(s.substr(0, op));
    int right = stoi(s.substr(op + 1));

    switch (s[op]) {
        case '+': return left + right;
        case '-': return left - right;
        case '*': return left * right;
        case '/': return left / right;
        case '%': return left % right;
    }
    return 0;
}
int main()
{
    string s;
    getline(cin,s);
    cout<<calculate(s)<<endl;
	return 0; 
}