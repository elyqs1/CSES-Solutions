#include     <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             pb   push_back
#define             se   second     
#define             fi   first
#define             el   '\n'
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
using namespace std;  
// using namespace __gnu_pbds;
// typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;   
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 2e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int st[maxn << 2][2], n, q;

struct SegmentTree
{
    void update(int id, int l, int r, int vt, int val, int type) 
    {
        if (l > vt || r < vt) return;
        if (l == r) {
            st[id][type] = val;
            return;
        }

        int mid = l + r >> 1; 
        update(id << 1, l, mid, vt, val, type);
        update(id << 1|1, mid + 1, r, vt, val, type);

        st[id][type] = min(st[id << 1][type], st[id << 1|1][type]);
    }

    int get(int id, int l, int r, int u, int v, int type) 
    {
    	if (u > v) return Inf;
        if (l > v || r < u) return Inf; 
        if (l >= u && r <= v) return st[id][type];

        int mid = l + r >> 1; 
        int get1 = get(id << 1, l, mid, u, v, type);
        int get2 = get(id << 1|1, mid + 1, r, u, v, type);

        return min(get1, get2); 
    }
} seg;

void solve()
{
	cin >> n >> q;
	for (int i=1; i<=n; i++) {
		int x; cin >> x;
		seg.update(1, 1, n, i, x + i, 1);
		seg.update(1, 1, n, i, x - i, 0);
	}

	while (q--) {
		int type, k; cin >> type >> k;
		if (type == 1) {
			int x; cin >> x;
			seg.update(1, 1, n, k, x - k, 0);
			seg.update(1, 1, n, k, x + k, 1);
		} else {
			cout << min(seg.get(1, 1, n, 1, k, 0) + k, seg.get(1, 1, n, k, n, 1) - k) << el;
		}
	}

}

signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}