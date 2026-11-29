#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
    int n;
    ll x;
    cin >> n >> x;

    vector<pair<ll, int>> arr(n);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i].first;
        arr[i].second = i + 1;
    }

    sort(arr.begin(), arr.end());

    int l = 0, r = n - 1;

    while (l < r)
    {
        ll sum = arr[l].first + arr[r].first;

        if (sum == x)
        {
            cout << arr[l].second << " " << arr[r].second << endl;
            return 0;
        }
        else if (sum < x)
        {
            l++;
        }
        else
        {
            r--;
        }
    }
    cout << -1 << endl;
}