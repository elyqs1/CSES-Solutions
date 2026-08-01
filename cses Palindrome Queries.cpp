#include             <bits/stdc++.h>
    
#define             ll   long long
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define        TimeRun   {End=clock();cerr<<"Time run: "<<(float)(End-Begin)/CLOCKS_PER_SEC<<"s"<<el;}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             se   second     
#define             fi   first
#define             el   '\n'
using namespace std;  

template<class X, class Y> bool maximize(X &a, const Y &b) { return (a < b ? a = b, 1 : 0); }
template<class X, class Y> bool minimize(X &a, const Y &b) { return (a > b ? a = b, 1 : 0); }

int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};

const int mods[] = {(int)1e9 + 7, (int)1e9 + 3};
const int  maxn  = 2e5 + 2;
const int base = 33;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
pair<int,int> stX[maxn << 2], stN[maxn << 2];
int n, m, pw[2][maxn];
string s;

struct SegmentTree
{
	pair<int,int> Merge(pair<int,int> a, pair<int,int> b, int len) {
		return make_pair(
			(1ll * a.fi * pw[0][len] + b.fi) % mods[0], 
			(1ll * a.se * pw[1][len] + b.se) % mods[1]
		);
	}
    void build(int id, int l, int r) 
    {
        if (l == r) {
            stX[id] = {s[l] - 'a' + 1, s[l] - 'a' + 1};
            stN[id] = {s[l] - 'a' + 1, s[l] - 'a' + 1};
            return;
        }

        int mid = l + r >> 1; 
        build(id << 1, l, mid);
        build(id << 1|1, mid + 1, r);

        stX[id] = Merge(stX[id << 1], stX[id << 1|1], r - mid);
        stN[id] = Merge(stN[id << 1|1], stN[id << 1], mid - l + 1);
    }
    void update(int id, int l, int r, int u, int v, char ch) 
    {
        if (l > v || r < u) return;
        if (l == r) {
            stX[id] = {ch - 'a' + 1, ch - 'a' + 1};
            stN[id] = {ch - 'a' + 1, ch - 'a' + 1};
            return;
        }

        int mid = l + r >> 1; 
        update(id << 1, l, mid, u, v, ch);
        update(id << 1|1, mid + 1, r, u, v, ch);

        stX[id] = Merge(stX[id << 1], stX[id << 1|1], r - mid);
        stN[id] = Merge(stN[id << 1|1], stN[id << 1], mid - l + 1);
    }

    pair<int,int> getX(int id, int l, int r, int u, int v) 
    {
        if (l >= u && r <= v) return make_pair(stX[id].fi, stX[id].se);

        int mid = l + r >> 1; 
        pair<int,int> res = {0, 0};
        if (u <= mid) {
        	res = Merge(res, getX(id<<1, l, mid, u, v), mid - max(l, u) + 1);
        }
        if (v > mid) {
        	res = Merge(res, getX(id<<1|1, mid+1, r, u, v), min(r, v) - mid);
        }
        return res;
    }

    pair<int,int> getN(int id, int l, int r, int u, int v) 
    {
        if (l >= u && r <= v) return make_pair(stN[id].fi, stN[id].se);

        int mid = l + r >> 1; 
        pair<int,int> res = {0, 0};        
        if (v > mid) {
        	res = Merge(res, getN(id<<1|1, mid+1, r, u, v), min(r, v) - mid);
        }
        if (u <= mid) {
        	res = Merge(res, getN(id<<1, l, mid, u, v), mid - max(l, u) + 1);
        }
        return res;
    }
} seg;
void query(int l, int r) {
	cout << (seg.getX(1, 1, n, l, r) == seg.getN(1, 1, n, l, r) ? "YES" : "NO") << el;
}
void solve() {
	cin >> n >> m >> s;
	s = ' ' + s;

	for (int type=0; type<=1; type++) {
		pw[type][0] = 1;
		for (int i=1; i<=n; i++) {
			pw[type][i] = 1ll * pw[type][i-1] * base % mods[type];
		}
	}
	seg.build(1, 1, n);
	while (m--) {
		int type; cin >> type;
		if (type == 1) {
			int pos; char x; cin >> pos >> x;
			seg.update(1, 1, n, pos, pos, x);
		} else {
			int l, r; cin >> l >> r;
			query(l, r);
		}
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 

    solve();
    
    TimeRun; return (0 ^ 0);
}