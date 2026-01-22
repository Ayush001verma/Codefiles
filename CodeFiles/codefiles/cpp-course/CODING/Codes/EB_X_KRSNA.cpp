#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;
#define iint __int128
#define int long long
#define mod1 998244353
#define mod2 1000000007
#define ldd long double
#define ii pair<int, int>
#define sz(r) ((int)r.size())
#define p0 cout << "0" << endl
#define p1 cout << "1" << endl
#define pm cout << "-1" << endl
#define pn cout << "NO" << endl
#define py cout << "YES" << endl
#define all(x) x.begin(), x.end()
#define allr(x) x.rbegin(), x.rend()

const int inf = 1e18;
const int N = 2e5 + 10;

void NeverEnf() {
    int n, q;
    cin >> n >> q;

    map<int,int> mp;
    ordered_multiset<int> mset;

    for(int i = 1; i <= n; i++){
        int x; cin >> x;
        mp[x]++;
        mset.insert(x);
    }

    while(q--){
        int k; cin >> k;

        if(k >= 0){
            mp[k]++;
            mset.insert(k);
        }
        else{
            k = abs(k);
            auto it = mset.find_by_order(k - 1);
            if(it != mset.end()){
                int val = *it;
                mp[val]--;
                mset.erase(it);
            }
        }
    }

    if(mset.empty()) p0;
    else cout << *mset.begin() << endl;
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        NeverEnf();
    }
    return 0;
}