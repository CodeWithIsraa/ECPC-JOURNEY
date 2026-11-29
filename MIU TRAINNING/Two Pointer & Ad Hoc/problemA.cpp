#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
   string s;
   cin >> s;
   int n = s.size();

   vector<int> pref(n + 1, 0);
   for (int i = 1; i < n; i++)
   {
      if (s[i - 1] == s[i])
      {
         pref[i] = pref[i - 1] + 1;
      }
      else
      {
         pref[i] = pref[i - 1];
      }
   }

   int q;
   cin >> q;
   while (q--)
   {
      int l, r;
      cin >> l >> r;

      cout << pref[r - 1] - pref[l - 1] << endl;
   }
}