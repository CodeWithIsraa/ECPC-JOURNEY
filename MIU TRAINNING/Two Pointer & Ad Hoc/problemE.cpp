#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;

        vector<ll> a(n);
        for (int i = 0; i < n; i++)
        {
            cin >> a[i];
        }

        string s;
        cin >> s;

        vector<ll> pref(n + 1);

        for (int i = 0; i < n; i++)
        {
            pref[i + 1] = pref[i] + a[i];
        }

        ll ans = 0;
        int l = 0, r = n - 1;

        while (l < r)
        {
            if (s[l] != 'L')
            {
                l++;
            }
            else if (s[r] != 'R')
            {
                r--;
            }
            else
            {
                ans += pref[r + 1] - pref[l];
                l++;
                r--;
            }
        }
        cout << ans << endl;
    }
}