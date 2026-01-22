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
const int MAXN = (300000 + 10);

void fastIO()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}
/*
                                    0
                                0       0
                            0       0       0
                        0       0       0       0
                    a[]     a[]     a[]     a[]     a[]

                    THIS TYPE OF SEGMENT TREE IS CREATED
*/

vector<int> segTree, lazy;
vector<bool> isPending;

int digitsum(int x)
{
    int sum = 0;
    while (x)
    {
        sum += x % 10;
        x /= 10;
    }
    return sum;
}

void constructTree(vector<int> &arr, int low, int high, int nodeIdx)
{
    if (low == high)
    {
        segTree[nodeIdx] = arr[low];
        return;
    }
    int mid = (low + high) / 2;
    constructTree(arr, low, mid, 2 * nodeIdx + 1);
    constructTree(arr, mid + 1, high, 2 * nodeIdx + 2);
    segTree[nodeIdx] = 0;
}

void lazypropagate(int low, int high, int nodeIdx)
{
    if (isPending[nodeIdx])
    {
        int val = lazy[nodeIdx];
        if (low != high)
        {
            lazy[2 * nodeIdx + 1] += lazy[nodeIdx];
            lazy[2 * nodeIdx + 2] += lazy[nodeIdx];
            isPending[2 * nodeIdx + 1] = true;
            isPending[2 * nodeIdx + 2] = true;
        }
        else
        {
            while (val and segTree[nodeIdx] >= 10)
            {
                segTree[nodeIdx] = digitsum(segTree[nodeIdx]);
                val--;
            }
        }
        lazy[nodeIdx] = 0;
        isPending[nodeIdx] = false;
    }
}

void updateRange(int low, int high, int l, int r, int nodeIdx)
{
    lazypropagate(low, high, nodeIdx);

    if (low > r || high < l) return;
    if (low >= l && high <= r)
    {
        lazy[nodeIdx]++;
        isPending[nodeIdx] = true;
        lazypropagate(low, high, nodeIdx);
        return;
    }
    int mid = (low + high) / 2;
    updateRange(low, mid, l, r, 2 * nodeIdx + 1);
    updateRange(mid + 1, high, l, r, 2 * nodeIdx + 2);
}

int querySum(int low, int high, int l, int r, int nodeIdx)
{
    lazypropagate(low, high, nodeIdx);
    if (low > r || high < l) return 0;
    if (low >= l && high <= r) return segTree[nodeIdx];
    int mid = (low + high) / 2;
    return querySum(low, mid, l, r, 2 * nodeIdx + 1) + querySum(mid + 1, high, l, r, 2 * nodeIdx + 2);
}

void Still_Here()
{
    int n, m;
    cin >> n >> m;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    segTree.assign(4 * n, 0);
    lazy.assign(4 * n, 0);
    isPending.assign(4 * n, false);
    constructTree(arr, 0, n - 1, 0);

    while (m--)
    {
        int type;
        cin >> type;
        if (type == 1)
        {
            int l, r;
            cin >> l >> r;
            updateRange(0, n - 1, l - 1, r - 1, 0);
        }
        else
        {
            int idx;
            cin >> idx;
            cout << querySum(0, n - 1, idx - 1, idx - 1, 0) << endl;
        }
    }
}

int32_t main()
{
    fastIO();
    int t = 1;
    cin >> t;
    while (t--)
    {
        Still_Here();
    }
    return 0;
}
