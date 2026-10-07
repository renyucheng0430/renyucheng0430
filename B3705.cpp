#include<iostream>
using namespace std;
int main() {
    string ans [] = {
        "B", 
        "A", 
        "8", 
        "50", 
        "6,5,4,3,2,1,", 
    };
    int T;
    cin >> T;
    cout << ans[T - 1] << endl;
    return 0;
}
