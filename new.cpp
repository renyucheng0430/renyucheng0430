#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string str ="apple,banana,orange";
    char delim = ',';
    const int MAX_PARTS = 10;
    string parts[MAX_PARTS];
    int partCount = 0;
    string current;
    for (char c : str) {
        if (c == delim){
            if (!current.empty() && partCount < MAX_PARTS) {
                parts[partCount++] = current;
                current.clear();
            }
            
        }else {
                current += c;
            }
    }
    if (!current.empty() && partCount < MAX_PARTS) {
        parts[partCount++] = current;
    }
    cout<<partCount<<endl;
    for (int i=0; i<partCount; i++){
        cout<<parts[i]<<endl;
    }
	return 0; 
}