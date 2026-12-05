#include<bits/stdc++.h>
using namespace std;
struct employee
{
    string name;
    string employee_id;
    struct DateOfOnboarding
    {
        int year;
        int month;
        int day;
    } date_of_onboarding;
};
int main()
{
    employee one={"Mike","scb2298097"};
    one.date_of_onboarding.year=2015;
    one.date_of_onboarding.month=13;
    one.date_of_onboarding.day=32;
    cout<<one.name<<one.employee_id<<one.date_of_onboarding.year<<"-"<<one.date_of_onboarding.month<<"-"<<one.date_of_onboarding.day<<endl;
}