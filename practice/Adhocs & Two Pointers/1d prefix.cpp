#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
    int n;
    cin >> n;

    vector<int> arr(n + 1);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    vector<int> prefix = arr;
    for (int i = 1; i < n; i++)
    {
        prefix[i] += prefix[i - 1];
    }
    
}