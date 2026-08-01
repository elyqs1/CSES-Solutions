#include     		<bits/stdc++.h>
	
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             pb   push_back
#define             se   second     
#define             fi   first
#define             el   '\n'
using namespace std;  

template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }

int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 2e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, st[maxn << 2], a[maxn];
vector<int> c;

struct SegmentTree
{
    void update(int id, int l, int r, int u, int v, int val) 
    {
        if (l > v || r < u) return;
        if (l == r) {
            st[id] = (st[id] + val) % Mod;
            return;
        }

        int mid = l + r >> 1; 
        update(id << 1, l, mid, u, v, val);
        update(id << 1|1, mid + 1, r, u, v, val);

        st[id] = (st[id << 1] + st[id << 1|1]) % Mod;
    }

    int get(int id, int l, int r, int u, int v) 
    {
        if (l > v || r < u) return 0; 
        if (l >= u && r <= v) return st[id];

        int mid = l + r >> 1; 
        int get1 = get(id << 1, l, mid, u, v);
        int get2 = get(id << 1|1, mid + 1, r, u, v);

        return (get1 + get2) % Mod; 
    }
} seg;
void solve() {
	cin >> n;
	for (int i=1; i<=n; i++) {
		cin >> a[i];
		c.pb(a[i]);
	}
	sort(all(c)); c.resize(unique(all(c)) - c.begin());
	for (int i=1; i<=n; i++) {
		a[i] = lower_bound(all(c), a[i]) - c.begin() + 1;
	}
	seg.update(1, 0, (int)c.size(), 0, 0, 1);
	int res = 0;
	for (int i=1; i<=n; i++) {
		int nw = seg.get(1, 0, (int)c.size(), 0, a[i]-1);
		seg.update(1, 0, (int)c.size(), a[i], a[i], nw);
		res = (res + nw) % Mod;
	}

	cout << res;
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}