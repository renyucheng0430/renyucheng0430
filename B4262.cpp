#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin>>n;
    map<string,int> cnt;      
    string word, ans;
    int maxn = 0;
    for (int i=0;i<n;i++)
    {
        cin>>word;
        for (int j=0;j<word.size();j++)
        {
            word[j] = tolower(word[j]);   
        }
        cnt[word]++;                      
        if (cnt[word] > maxn)             
        {
            maxn = cnt[word];
            ans = word;
        }
    }
    cout<<ans<<endl;
    return 0;
}