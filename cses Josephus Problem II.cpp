#include             <bits/stdc++.h>
    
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

template<class X, class Y> bool maximize(X &a, const Y &b) { return (a < b ? a = b, 1 : 0); }
template<class X, class Y> bool minimize(X &a, const Y &b) { return (a > b ? a = b, 1 : 0); }

int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 2e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int st[maxn << 2], n, k, start, Left;

struct SegmentTree
{
    void update(int id, int l, int r, int u, int v, int val) {
        if (l > v || r < u) return;
        if (l == r) {
            st[id] = val;
            return;
        }
        int mid = l + r >> 1; 
        update(id << 1, l, mid, u, v, val);
        update(id << 1|1, mid + 1, r, u, v, val);
        st[id] = st[id << 1] + st[id << 1|1];
    }
    int find(int id, int l, int r, int k) {
    	if (l == r) {
    		return l;
    	}
    	int mid = l + r >> 1;
    	if (st[id<<1]-1 >= k) return find(id<<1, l, mid, k);
    	return find(id<<1|1, mid+1, r, k-st[id<<1]);
    }
} seg;
void solve() {
	cin >> n >> k;
	for (int i=1; i<=n; i++) {
		seg.update(1, 0, n-1, i-1, i-1, 1);
	}
	Left = n;
	start = 0;
	while (Left) {
		int id = seg.find(1, 0, n-1, (start + k) % Left);
		seg.update(1, 0, n-1, id, id, 0);
		cout << id + 1 << ' ';
		start = (start + k) % Left;
		Left--;
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}