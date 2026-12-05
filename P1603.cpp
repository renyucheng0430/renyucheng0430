#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string line, word;
    getline(cin, line);
    stringstream ss(line);
    
    map<string, int> value = {
        {"zero", 0}, {"one", 1}, {"two", 2}, {"three", 3},
        {"four", 4}, {"five", 5}, {"six", 6}, {"seven", 7},
        {"eight", 8}, {"nine", 9}, {"ten", 10}, {"eleven", 11},
        {"twelve", 12}, {"thirteen", 13}, {"fourteen", 14},
        {"fifteen", 15}, {"sixteen", 16}, {"seventeen", 17},
        {"eighteen", 18}, {"nineteen", 19}, {"twenty", 20},
        {"a", 1}, {"both", 1}, {"another", 1},
        {"first", 1}, {"second", 2}, {"third", 3}
    };
    
    vector<string> nums;
    while (ss >> word) {
        if (word == ".") continue;
        if (!word.empty() && word.back() == '.') word.pop_back();
    
        auto it = value.find(word);
        if (it != value.end()) {
            int square = it->second * it->second % 100;
            string number = to_string(square);
            if (number.size() == 1) number = "0" + number;
            nums.push_back(number);
        }
    }

    sort(nums.begin(), nums.end(), [](const string& a, const string& b) {
        return a + b < b + a;
    });

    string password;
    for (const string& number : nums) {
        password += number;
    }

    size_t firstNonZero = password.find_first_not_of('0');
    if (firstNonZero == string::npos) {
        cout << 0 << '\n';
    } else {
        cout << password.substr(firstNonZero) << '\n';
    }
	return 0; 
}