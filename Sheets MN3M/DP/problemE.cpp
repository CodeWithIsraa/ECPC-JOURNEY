#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll INF = 1e9 + 7;

int main()
{
    int h, w;
    cin >> h >> w;
    vector<string> grid(h);
    for (auto &x : grid)
        cin >> x;

    vector<vector<ll>> dp(h, vector<ll>(w, 0));
    dp[0][0] = 1;

    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            if (grid[i][j] == '#')
                continue;
            if (i - 1 >= 0)
                dp[i][j] = (dp[i][j] + dp[i - 1][j]) % INF;
            if (j - 1 >= 0)
                dp[i][j] = (dp[i][j] + dp[i][j - 1]) % INF;
        }
    }

    cout << dp[h - 1][w - 1] << endl;
}