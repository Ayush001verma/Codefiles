
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) x.begin(), x.end()

void Solve() {
    int n;
    cin >> n;

    map<int, map<int, int>> mp;

    for(int i = 0; i < n; i++){
        int x1, x2, y1, y2;
        cin >> x1 >> x2 >> y1 >> y2;

        for(int x = x1; x <= x2; x++){
            mp[x][y1]++;
            mp[x][y2 + 1]--;
        }
    }

    // Prefix sum on y for each x
    for(auto &it : mp){
        int curr = 0;
        for(auto &itt : it.second){
            curr += itt.second;
            itt.second = curr;
        }
    }

    int q;
    cin >> q;

    while(q--){
        int x, y;
        cin >> x >> y;

        int ans = 0;
        if(mp.count(x)){
            auto it = mp[x].upper_bound(y);
            if(it != mp[x].begin()){
                --it;
                ans = it->second;
            }
        }

        cout << ans << " ";
    }
    cout << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    Solve();
}