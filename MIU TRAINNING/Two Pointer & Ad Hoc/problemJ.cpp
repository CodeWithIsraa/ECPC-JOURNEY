#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
    int n;
    cin >> n;

    vector<ll> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    set<ll> window;

    int l = 0;
    int ans = 0;

    for (int r = 0; r < n; r++)
    {
        while (window.count(a[r]))
        {
            window.erase(a[l]);
            l++;
        }
        window.insert(a[r]);
        ans = max(ans, r - l + 1);
    }
    cout << ans << endl;
}