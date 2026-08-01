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
const int  maxn  = 2e5 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int st[maxn << 2], last[maxn], n, q, initVal[maxn];
set<pii> S;
pii a[maxn];

struct SegmentTree
{
    void build(int id, int l, int r) 
    {
        if (l == r) {
            st[id] = last[l];
            return;
        }

        int mid = l + r >> 1; 
        build(id << 1, l, mid);
        build(id << 1|1, mid + 1, r);

        st[id] = max(st[id << 1], st[id << 1|1]);
    }
    void update(int id, int l, int r, int u, int v, int val) {
        if (l > v || r < u) return;
        if (l == r) {
            st[id] = val;
            return;
        }

        int mid = l + r >> 1; 
        update(id << 1, l, mid, u, v, val);
        update(id << 1|1, mid + 1, r, u, v, val);

        st[id] = max(st[id << 1], st[id << 1|1]);
    }

    int get(int id, int l, int r, int u, int v)  {
        if (l > v || r < u) return 0; 
        if (l >= u && r <= v) return st[id];

        int mid = l + r >> 1; 
        int get1 = get(id << 1, l, mid, u, v);
        int get2 = get(id << 1|1, mid + 1, r, u, v);

        return max(get1, get2); 
    }
} seg;
void solve() {
	cin >> n >> q;
	for (int i=1; i<=n; i++) {
		cin >> a[i].fi;
		a[i].se = i;
		initVal[i] = a[i].fi;
		S.insert(a[i]);
	}
	sort(a + 1, a + n + 1);
	for (int i=2; i<=n; i++) {
		if (a[i].fi == a[i-1].fi) {
			last[a[i].se] = a[i-1].se;
		}
	}

	seg.build(1, 1, n);
	
	while (q--) {
		int type, u, v; cin >> type >> u >> v;
		if (type == 1) {
			if (v == initVal[u]) continue;
			// change i
			auto id = S.lower_bound({v, u});
			if (id != S.begin()) {
				--id;
				if ((*id).fi != v) 
					seg.update(1, 1, n, u, u, 0);
				else 
					seg.update(1, 1, n, u, u, (*id).se);
			} else
				seg.update(1, 1, n, u, u, 0);
			// change new j (L[j] = i)
			id = S.upper_bound({v, u});
			if (id != S.end() && (*id).fi == v) {
				seg.update(1, 1, n, (*id).se, (*id).se, u);
			}
			// change old j (L[j] = i)	
			S.erase({initVal[u], u});
			S.insert({v, u});		

			id = S.upper_bound({initVal[u], u});
			auto id2 = S.lower_bound({initVal[u], u});
			if (id2 != S.begin()) {
				--id2;
				if (id != S.end()) {
					if ((*id2).fi != initVal[u] || (*id).fi != initVal[u])
						seg.update(1, 1, n, (*id).se, (*id).se, 0);
					else
						seg.update(1, 1, n, (*id).se, (*id).se, (*id2).se);
				}
			} else
			if (id != S.end()) seg.update(1, 1, n, (*id).se, (*id).se, 0);

			
			initVal[u] = v;
		} else 
			cout << (seg.get(1, 1, n, u, v) >= u ? "NO" : "YES") << el;
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}