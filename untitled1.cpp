#include<bits/stdc++.h>
using namespace std;
char s[105], s1[105];
int main() {
	cin >> s >> s1;
	int len1 = strlen(s), len2 = strlen(s1);
	if (len1 < len2 || len2 <= 0) {
		cout << -1;
		return 0;
	}
	for (int i = 0; i <= len1-len2; i++) {
		int j;
		for (j = 0; j < len2; j++) {
			if (s[i + j] != s1[j]) {
				break;
			}
		}
		if (j == len2) {
			cout << i;
			return 0;
		}
	}
	return 0;
}
