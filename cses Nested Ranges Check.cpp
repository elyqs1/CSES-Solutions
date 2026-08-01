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
struct node
{
	int fi,se,id;	
};

vector<node> a;
multiset<pii> s;
bool contain[maxn], contained[maxn];
int n;

void solve() {
	cin >> n;
	for (int i=1; i<=n; i++) {
		int x,y; cin >> x >> y;
		a.pb({x, y, i});
	}

	sort(all(a), [&](node a, node b) {
		if (a.se == b.se) {
			return a.fi > b.fi;
		}
		return a.se < b.se;
	});	

	for (auto x : a) {
		auto id = s.lower_bound({x.fi, -1});
		if (id != s.end()) {
			contain[x.id] = 1;
		}
		s.insert({x.fi, x.id});
	}

	sort(all(a), [&](node a, node b) {
		if (a.se == b.se) {
			return a.fi < b.fi;
		}
		return a.se > b.se;
	});	

	s.clear();
	// for (auto x : a) cout << x.fi << ' ' << x.se << el;

	for (auto x : a) {
		auto id = s.upper_bound({x.fi, Inf});
		if (id != s.begin()) {
			contained[x.id] = 1;
		}
		s.insert({x.fi, x.id});
	}

	for (int i=1; i<=n; i++) cout << contain[i] << ' '; cout << el;
	for (int i=1; i<=n; i++) cout << contained[i] << ' '; cout << el;


}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}