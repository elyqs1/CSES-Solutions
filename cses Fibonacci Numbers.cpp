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
const int  maxn  = 1e5 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
ll n;

void add(int &x, int y) {
    x += y;
    if (x >= Mod) x -= Mod;
}
struct Matrix
{
    int a[2][2];
    Matrix() {
        for (int i=0; i<2; i++) {
            for (int j=0; j<2; j++) a[i][j] = 0;
        }
    }
};

Matrix MatrixMul(Matrix a, Matrix b) {
    Matrix res;
    for (int i=0; i<2; i++) {
        for (int j=0; j<2; j++) {
            for (int k=0; k<2; k++)
                add(res.a[i][j], 1ll * a.a[i][k] * b.a[k][j] % Mod); 
        }
    }
    return res;
}
Matrix UnitMatrix(int n) {
    Matrix res;
    for (int i=0; i<n; i++) res.a[i][i] = 1;
    return res;
}
Matrix MatrixPow(Matrix a, ll k) {
    if (k == 0) 
        return UnitMatrix(2);

    Matrix x = MatrixPow(a, k >> 1);
    x = MatrixMul(x, x);
    if (k & 1)
        x = MatrixMul(x, a);

    return x;
}
void solve() {
    cin >> n;
    if (n == 1 || !n) {
        cout << n;  
        return;
    }

    Matrix m;
    m.a[0][0] = 0;
    m.a[0][1] = 1;
    m.a[1][0] = 1;
    m.a[1][1] = 1;
    Matrix t = MatrixPow(m, n - 2);
    cout << (t.a[0][1] + t.a[1][1]) % Mod;
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 

    solve();
    
    TimeRun; return (0 ^ 0);
}
