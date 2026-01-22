#include <bits/stdc++.h>
using namespace std;
#define int long long
using ldd = long double;
typedef pair<int, int> pii;
#define all(x) x.begin(), x.end()
#define allr(x) x.rbegin(), x.rend()
#define py cout << "YES" << endl
#define pn cout << "NO" << endl
#define pm cout << "-1\n";
#define po cout << "0\n";
/*
==========================================================================
  ███████ ████████ ██ ██      ██         ██   ██ ███████ ███████ ███████
  ██         ██    ██ ██      ██         ██   ██ ██      ██   ██ ██
  ███████    ██    ██ ██      ██         ███████ █████   ██████  ███████
       ██    ██    ██ ██      ██         ██   ██ ██      ██   ██ ██
  ███████    ██    ██ ███████ ███████    ██   ██ ███████ ██   ██ ███████
==========================================================================
*/
const int MOD1 = (998244353);
const int MOD2 = (1000000007);
const int INF = (1e18);
const int N = (1e9);

void fastIO()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

void Still_Here()
{
    int n; cin>>n;
    // sweepline;
    map<int,int>mp;
    for(int i = 1; i <= n; i++){
        int l,r; cin>>l>>r;
        mp[l]++;
        mp[r]--;
    }
    int prev = 0;
    int maxi = 0;
    for(auto it = mp.begin(); it != mp.end(); it++){
        int f = (*it).first;
        mp[f] += prev;
        prev = mp[f];
        maxi = max(maxi,mp[f]);
    }
    for(auto & i : mp){
        if(i.second == maxi){
            cout << i.first << " " << maxi << endl;
            return;
        }
    }
}

int32_t main()
{
    fastIO();
    int t = 1;
    // cin >> t;
    while (t--)
    {
        Still_Here();
    }
    return 0;
}