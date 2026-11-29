#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
    int n, t;
    cin >> n >> t;

    vector<ll> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    int l = 0, ans = 0;
    ll CR = 0;

    for (int r = 0; r < n; r++)
    {
        CR += a[r];

        while (CR > t)
        {
            CR -= a[l];
            l++;
        }
        ans = max(ans, (r - l + 1));
        
    }
            cout << ans << endl;
}