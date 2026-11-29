#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main()
{
    int n;
    cin>>n;
    vector<ll>v(n+1),sorted(n+1);
    for(int i=1;i<=n;i++){
        cin>>v[i];
        sorted[i]=v[i];
    }
    sort(sorted.begin(),sorted.end());

    for(int i=1;i<=n;i++){
        v[i]=v[i-1]+v[i];
        sorted[i]=sorted[i-1]+sorted[i];
    }

    int q;
    cin>>q;

    while(q--){
        int t,l,r;
        cin>>t>>l>>r;
        if(t==1){
            cout<<v[r]-v[l-1]<<endl;
        }
        else{
            cout<<sorted[r]-sorted[l-1]<<endl;
        }
    }

}