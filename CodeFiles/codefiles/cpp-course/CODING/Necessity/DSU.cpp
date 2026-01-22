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
  ███████ ████████ ██ ██      ██         ██   ██ ███████ ███████ ███████
  ██         ██    ██ ██      ██         ██   ██ ██      ██   ██ ██
  ███████    ██    ██ ██      ██         ███████ █████   ██████  ███████
       ██    ██    ██ ██      ██         ██   ██ ██      ██   ██ ██
  ███████    ██    ██ ███████ ███████    ██   ██ ███████ ██   ██ ███████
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

///////////////////////////-----------------DSU---------------------------------//////////////////////////////////////////
class Disjointset
{
    vector<int> rank, parent, size;

public:
    Disjointset(int n)
    {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n + 1);
        for (int i = 0; i <= n; i++)
        {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int find_ultimate_parent(int node)
    {
        if (node == parent[node])
            return node;
        return parent[node] = find_ultimate_parent(parent[node]);
    }

    void union_by_rank(int u, int v)
    {
        int ulp_u = find_ultimate_parent(u);
        int ulp_v = find_ultimate_parent(v);
        if (ulp_u == ulp_v)
            return;
        if (rank[ulp_u] < rank[ulp_v])
        {
            parent[ulp_u] = ulp_v;
        }
        else if (rank[ulp_v] < rank[ulp_u])
        {
            parent[ulp_v] = ulp_u;
        }
        else
        {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void union_by_size(int u, int v)
    {
        int ulp_u = find_ultimate_parent(u);
        int ulp_v = find_ultimate_parent(v);
        if (ulp_u == ulp_v)
            return;
        if (size[ulp_u] < size[ulp_v])
        {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else
        {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
    // get size of group to which a node is connected
    int get_size(int node)
    {
        return size[find_ultimate_parent(node)];
    }
};

//////////////////////////////---------------------------------------------------------/////////////////////////////////////////

void Still_Here()
{
    int n;
    cin>>n;
    vector<int>v(n+1);
    Disjointset ds(n);
    for(int i = 1; i <= n; i++){
        cin>>v[i];
    }
    for(int i = 1; i <= n; i++){
        ds.union_by_size(i,v[i]);
    }
    int cnt = 0;
    for(int i = 1; i <= n; i++){
        int p = ds.find_ultimate_parent(i);
        if(p == i){
            cnt++;
        }
    }
    cout << cnt << endl;
}

int32_t main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin >> t;
    while (t--)
    {
        Still_Here();
    }
    return 0;
}