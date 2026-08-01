#include             <bits/stdc++.h>
    
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define        TimeRun   {End=clock();cerr<<"Time run: "<<(float)(End-Begin)/CLOCKS_PER_SEC<<"s"<<el;}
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
const int  maxn  = 2e6 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const int  mod[] = {(int)1e9 + 7, (int)1e9 + 3};
const int  base  = 29;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
string s;
int n;

struct Hash
{
	int h[2];
	friend Hash operator + (const Hash &a, const char &ch) {
		Hash res;
		for (int j=0; j<=1; j++)
			res.h[j] = ((1ll * a.h[j] * base % mod[j]) + (ch - 'a' + 1)) % mod[j];
		return res;
	}
	friend bool operator == (const Hash &a, const Hash &b) {
		return (a.h[0] == b.h[0] && a.h[1] == b.h[1]);
	}	
};

Hash powB[maxn], hashS[maxn];

void buildPowBase(int n) {
	powB[0].h[1] = powB[0].h[0] = 1;
	for (int j=0; j<=1; j++)
		for (int i=1; i<=n; i++) 
			powB[i].h[j] = 1ll * powB[i-1].h[j] * base % mod[j];
}
Hash getHash(Hash arr[], int l, int r) {
	Hash res;
	for (int j=0; j<=1; j++) {
		res.h[j] = ((arr[r].h[j] - 1ll * arr[l-1].h[j] * powB[r-l+1].h[j] % mod[j]) + mod[j]) % mod[j];
	}
	return res;
}

void solve() {
	cin >> s;
	n = (int)s.size();
	s = s + s.substr(0, (int)s.size()-1);
	s = ' ' + s;

	buildPowBase((int)s.size());
	for (int i=1; i<(int)s.size(); i++) {
		hashS[i] = hashS[i-1] + s[i];
	}
	int startMin = 1;
	for (int i=2; i<=n; i++) {
		int l = 1, r = n, lenSame = 0;
		while (l <= r) {
			int mid = l + r >> 1;
			if (getHash(hashS, startMin, startMin+mid-1) == getHash(hashS, i, i+mid-1)) {
				lenSame = mid;
				l = mid + 1;
			} else
				r = mid - 1;
		}
		if (lenSame < n && s[startMin+lenSame] > s[i+lenSame]) {
			startMin = i;
		}
	}
	cout << s.substr(startMin, n);
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 

    solve();
    
    TimeRun; return (0 ^ 0);
}