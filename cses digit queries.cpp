#include       <bits/stdc++.h>
 //#include       <ext/pb_ds/assoc_container.hpp>
 //#include       <ext/pb_ds/tree_policy.hpp>
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define           el   '\n'
#define           fi   first
#define           se   second        
#define           ll   long long
#define           pb   push_back
#define           pf   push_front
#define           lb   lower_bound
#define           ub   upper_bound 
#define          vll   vector<ll> 
#define          vii   vector<int> 
#define          pll   pair<ll, ll> 
#define          pii   pair<int, int>
#define     gcd(a,b)   (__gcd(a,b))
#define     lcm(a,b)   (1LL*a*b/gcd(a,b))
#define    mem(c, x)   memset(c, x, sizeof(c))
#define      TimeRun   {End = clock();cerr<<"Time run: "<< (float)(End-Begin)/CLOCKS_PER_SEC <<"s"<< el;}    
#define        io(x)   if (fopen(x".inp", "r")){ freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/         

/* Author :  BlueViolet ~~ LeQuangHuy < VNG Speacialized High School :3 > */   

using namespace std; 
//using namespace __gnu_pbds;
//typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;
/* ordered_set : order_of_key(k) count_num_element < k
                 find_by_order(k) K-th element in set  */        
/*~~~~~~~~~~~~~~~~~~~~~~~~~~*/
const ll Inf = 1e18 + 9;
const ll Mod =  1e9 + 7;
const ll MaxN = 1e5 + 9;
const ll base = 311;
ll sqr(ll a) {  return (a)*(a);  }
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
/*  |~~~~~~~ [ Var ] ~~~~~~~~|  */ 
 
    ll p10[20], p9[20], p[20];
    vll sl;

/*  |~~~~~~~~~~~~~~~~~~~~~~~~|  */

void preprocess() {

    p10[0] = 0; p9[0] = 0;

    for (int i=1; i<18; i++) {
        if (i==1) p10[i] = 1; else  p10[i] = p10[i-1] * 10;
        p9[i] = p9[i-1] * 10 + 9; 
    }

    /*
        1 -> 9
        10 -> 99
        .....
    */

    sl.pb(0);
    int i = 1;
    p[0] = 0;

    while (1)
    {
        ll k = (p9[i] - p10[i] + 1) * i + sl.back();
        if (k > 1e18 || k < 0) break;
        sl.pb(k);    
        i++;
    }

    /*
        1 -> 9 : 9 digits
        10 -> 99 : 180 digits
        100 -> 999 : 2700 digits
    */

}

signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 

    preprocess();

    int t; cin >> t; 
    while (t--)
    {
        ll n; cin >> n; 
        int id = lb(sl.begin(), sl.end(), n) - sl.begin();

        ll stdigit = sl[id-1] + 1, st = p10[id];
        ll l = p10[id], r = p9[id], val = 0;

        // bs de tim so tu nhien co vi tri chu so dau tien <= n va lon nhat

        while (l <= r) 
        {
            ll mid = (l + r) / 2;
            ll z = ((mid-st)*id + stdigit);
            if (z > n) r = mid - 1; else val = mid, l = mid + 1;
        }

        ll z = n - ((val-st)*id + stdigit); 
        string s = to_string(val);
        char res = s[z];
        cout << res << el;
    }





   
   TimeRun; return (0 ^ 0);
}