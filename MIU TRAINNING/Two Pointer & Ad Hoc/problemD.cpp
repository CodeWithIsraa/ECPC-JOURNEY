#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
    int n, q;
    cin >> n >> q;

    vector<ll> p(n);
    for (int i = 0; i < n; i++)
    {
        cin >> p[i];
    }

    sort(p.rbegin(), p.rend());

    vector<ll> pref(n + 1);
    for (int i = 1; i <= n; i++)
    {
        pref[i] = pref[i - 1] + p[i - 1];
    }

    while (q--)
    {
        int x, y;
        cin >> x >> y;

        // pref[x]
        // pref[x-y]

        ll ans = pref[x] - pref[x - y];
        cout << ans << endl;
    }
}