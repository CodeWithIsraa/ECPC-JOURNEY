#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n, q;
        cin >> n >> q;
        vector<long long> pref(n + 1, 0);
        for (int i = 1; i <= n; i++)
        {
            long long x;
            cin >> x;
            pref[i] = pref[i - 1] + x;
        }
        for (int i = 0; i < q; i++)
        {
            long long l, r, k;
            cin >> l >> r >> k;
            long long sum = pref[n] - (pref[r] - pref[l - 1]) + ((r - l + 1) * k);
            if (sum % 2 == 0)
            {
                cout << "NO\n";
            }
            else
            {
                cout << "YES\n";
            }
        }
    }
}