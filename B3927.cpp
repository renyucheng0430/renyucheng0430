#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    map<string, string> dict;
    for (int i = 0; i < n; i++) {
        string a, b;
        cin >> a >> b;
        dict[a] = b;
    }
    string s;
    cin >> s;

    string word = "";
    for (int i = 0; i <= (int)s.size(); i++) {
        if (i < (int)s.size() && s[i] >= 'a' && s[i] <= 'z') {
            word += s[i];
        } else {
            if (!word.empty()) {
                if (dict.count(word)) cout << dict[word];
                else cout << "UNK";
                word.clear();
            }
            if (i < (int)s.size()) cout << s[i];
        }
    }
    cout << endl;
    return 0;
}