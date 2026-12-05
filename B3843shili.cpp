#include<bits/stdc++.h>
using namespace std;

// 判断单个字符是否合法（条件1）
bool ok_char(char c)
{
    if(islower(c)) return true;
    if(isupper(c)) return true;
    if(isdigit(c)) return true;
    if(c == '!' || c == '@' || c == '#' || c == '$') return true;
    return false;
}

// 判断一个密码字符串是否合规
bool check(string s)
{
    int len = s.size();
    // 条件2：长度
    if(len < 6 || len >12) return false;

    bool has_low = false, has_up = false, has_digit = false, has_sp = false;
    for(char c : s)
    {
        if(!ok_char(c)) return false; // 条件1不满足
        if(islower(c)) has_low = true;
        else if(isupper(c)) has_up = true;
        else if(isdigit(c)) has_digit = true;
        else if(c == '!' || c == '@' || c == '#' || c == '$') has_sp = true;
    }
    // 条件3：必须有特殊字符，且大小写数字至少两类
    if(!has_sp) return false;
    int cnt = 0;
    if(has_low) cnt++;
    if(has_up) cnt++;
    if(has_digit) cnt++;
    if(cnt >= 2) return true;
    return false;
}

int main()
{
    string line;
    getline(cin, line);
    stringstream ss(line);
    string pwd;
    // 按逗号分割字符串
    while(getline(ss, pwd, ','))
    {
        if(check(pwd))
        {
            cout << pwd << '\n';
        }
    }
    return 0;
}