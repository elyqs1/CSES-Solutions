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
const int  maxn  = 1e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, m;
string s;

struct Treap
{
	struct node
	{
		int prior, sz;
		char ch;
		node *l, *r;
		node(char x) {
			l = r = NULL;
			prior = rand();
			sz = 1;
			ch = x;
		}
	};
	int size(node *u) {
		if (!u) return 0;
		return u->sz;
	}
	void split(node *tr, node *&L, node *&R, int k) {
		if (!tr) {
			L = R = NULL;
			return;
		} 
		if (size(tr->l) < k) {
			split(tr->r, tr->r, R, k - size(tr->l) - 1);
			L = tr;
		} else {
			split(tr->l, L, tr->l, k);
			R = tr;
		}
		tr->sz = size(tr->l) + size(tr->r) + 1;
	}
	void merge(node *&tr, node *L, node *R) {
		if (!R) {
			tr = L;
		} else 
		if (!L) {
			tr = R;
		} else {			
			if (L->prior > R->prior) {
				merge(L->r, L->r, R);
				tr = L;
			} else {
				merge(R->l, L, R->l);
				tr = R;
			}
		}
		tr->sz = size(tr->l) + size(tr->r) + 1;

	}
	void print(node *tr) {
		if (!tr) return;
		print(tr->l);
		cout << tr->ch;
		print(tr->r);
	}
} treap;

void solve() {
	cin >> n >> m >> s;
	Treap::node *tr = NULL;
	for (char x : s) {
		Treap::node *u = new Treap::node(x);
		treap.merge(tr, tr, u);
	}

	while (m--) {
		int l, r; cin >> l >> r;
		Treap::node *a = NULL, *b = NULL, *c = NULL, *d = NULL;
		treap.split(tr, a, b, r);
		treap.split(a, d, c, l-1);
		treap.merge(tr, d, b);
		treap.merge(tr, tr, c);
	}
	treap.print(tr);
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}

/* stuff you should look for
 * int overflow, array bounds
 * special cases (n=1?)
 * do smth instead of nothing and stay organized
 * WRITE STUFF DOWN
 * DON'T GET STUCK ON ONE APPROACH ^-^
 */