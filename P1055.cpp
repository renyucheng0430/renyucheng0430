#include<bits/stdc++.h> 
using namespace std;
char Check_if_the_ISBN_code_is_correct(string s)
{
    int sum = 0;
    for (int i = 0; i < 9; ++i) {
        if (s[i]!='-') {
            sum += (s[i] - '0') * (i + 1);
        }
    }
    int remainder = sum % 11;
    if (remainder == 10) {
        return 'X';
    } else {
        return ('0' + remainder);
    }
}
int main()
{
    string s;
    cin>>s;
    if (Check_if_the_ISBN_code_is_correct(s) == s[12]) {
        cout<<"Right"<<endl;
    } else {
        cout<<s.substr(0, 11)<<"-"<<Check_if_the_ISBN_code_is_correct(s)<<endl;
    }
	return 0; 
}