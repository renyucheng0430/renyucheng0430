#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int n;
    cin>>n;
    string student,max;
    int maxscore=0;
    for(int i=0;i<n;i++)
    {
        int score;
        cin>>score>>student;
        if(score>maxscore)
        {
            maxscore=score;
            max=student;
        }
    }
    cout<<max<<endl;
    
	return 0; 
}