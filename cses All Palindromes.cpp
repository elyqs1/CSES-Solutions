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
int odd[maxn], even[maxn], n;
string s;

void manacher() {
	int l = 1, r = 0;
	for (int i=1; i<=n; i++) {
		if (i <= r) {
			odd[i] = min(r-i, odd[l + (r - i)]);
		}
		while (i + odd[i] + 1 <= n && i - odd[i] - 1 > 0 && s[i+odd[i]+1] == s[i-odd[i]-1]) {
			odd[i]++;
		}
		if (i + odd[i] > r) {
			r = i + odd[i];
			l = i - odd[i];
		}
	}
	l = 1, r = 0;
	for (int i=1; i<n; i++) {
		int j = i + 1;
		if (j <= r) {
			even[i] = min(r-j+1, even[l + (r - j)]);
		}
		while (j + even[i] <= n && i - even[i] > 0 && s[j+even[i]] == s[i-even[i]]) {
			even[i]++;
		}
		if (i + even[i] > r) {
			r = i + even[i];
			l = j - even[i];
		}
	}
}
struct SegmentTree
{
	int st[maxn << 2], lz[maxn << 2];
    void down(int id, int l, int r) 
    {
        if (!lz[id]) return;

        lz[id << 1] = lz[id];
        lz[id << 1|1] = lz[id];

        st[id << 1] = lz[id];
        st[id << 1|1] = lz[id];

        lz[id] = 0;
    }
    void update(int id, int l, int r, int u, int v, int val) 
    {
        if (l > v || r < u) return;
        if (u <= l && r <= v) {
            st[id] = val;
            lz[id] = val;
            return;
        }
        int mid = l + r >> 1; 
        down(id, l, r);
        update(id << 1, l, mid, u, v, val);
        update(id << 1|1, mid + 1, r, u, v, val);
    }

    int get(int id, int l, int r, int u, int v) 
    {
        if (l > v || r < u) return Inf; 
        if (l >= u && r <= v) return st[id];

        int mid = l + r >> 1; 
        down(id, l, r);
        int get1 = get(id << 1, l, mid, u, v);
        int get2 = get(id << 1|1, mid + 1, r, u, v);

        return min(get1, get2); 
    }
} segO;
struct SegmentTree2
{
	int st[maxn << 2], lz[maxn << 2];
    void down(int id, int l, int r) 
    {
        if (!lz[id]) return;

        lz[id << 1] = lz[id];
        lz[id << 1|1] = lz[id];

        st[id << 1] = lz[id];
        st[id << 1|1] = lz[id];

        lz[id] = 0;
    }
    void update(int id, int l, int r, int u, int v, int val) 
    {
        if (l > v || r < u) return;
        if (u <= l && r <= v) {
            st[id] = val;
            lz[id] = val;
            return;
        }
        int mid = l + r >> 1; 
        down(id, l, r);
        update(id << 1, l, mid, u, v, val);
        update(id << 1|1, mid + 1, r, u, v, val);
    }

    int get(int id, int l, int r, int u, int v) 
    {
        if (l > v || r < u) return Inf; 
        if (l >= u && r <= v) return st[id];

        int mid = l + r >> 1; 
        down(id, l, r);
        int get1 = get(id << 1, l, mid, u, v);
        int get2 = get(id << 1|1, mid + 1, r, u, v);

        return min(get1, get2); 
    }
} segE;

void solve() {
	cin >> s;  n = (int)s.size();
	s = ' ' + s;
	manacher();
	for (int i=n; i>=1; i--) {
		segO.update(1, 1, n, i, i+odd[i], i);
		segE.update(1, 1, n, i+1, i+even[i], i);
	}
	for (int i=1; i<=n; i++) {
		int m1 = segO.get(1, 1, n, i, i);
		int m2 = segE.get(1, 1, n, i, i);
		cout << max((i-m1)*2+1, (m2 ? (i-m2)*2 : 0)) << ' ' ;
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}