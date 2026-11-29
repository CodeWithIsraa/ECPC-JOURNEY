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

        vector<ll> w(n);
        for (int i = 0; i < n; i++)
        {
            cin >> w[i];
        }

        int l = 0, r = n - 1;
        ll sumAlice = 0, sumBob = 0;
        int ans = 0;

        while (l <= r)
        {
            if (sumAlice <= sumBob)
            {
                sumAlice += w[l];
                l++;
            }
            else
            {
                sumBob += w[r];
                r--;
            }
            if (sumAlice == sumBob)
            {
                int total = l + (n - 1 - r);
                ans = max(ans, total);
            }
        }
        cout << ans << endl;
    }
}