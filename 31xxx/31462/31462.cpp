#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include<ext/rope>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("fma")
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;

#define x first
#define y second
#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()
#define compress(x) sort(all(x)), x.erase(unique(all(x)), x.end())

typedef long long ll;
typedef long double ld;
typedef __int128 i128;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vll;
template<typename T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<typename T> T sq(T x) { return x*x; }

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3f;
const ld PI = acosl(-1);
const ld EPS = 1e-10;

mt19937 rd((unsigned)chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<int> rnd_int(0, 0); // rnd_int(rd)
uniform_real_distribution<double> rnd_real(0, 1); // rnd_real(rd)

string s[5000];
bool chk[5000][5000];

int main() {
  cin.tie(0)->sync_with_stdio(0);
  int n;cin>>n;
  for(int i=0;i<n;i++)cin>>s[i];
  for(int i=0;i<n;i++){
    for(int j=0;j<=i;j++){
      if(chk[i][j])continue;
      if(i+1<n&&j+1<=i+1&&s[i][j]=='R'&&s[i+1][j]=='R'&&s[i+1][j+1]=='R'&&!chk[i][j]&&!chk[i+1][j]&&!chk[i+1][j+1]){
        chk[i][j]=chk[i+1][j]=chk[i+1][j+1]=1;
      }
      if(j&&i+1<n&&s[i][j]=='B'&&s[i][j-1]=='B'&&s[i+1][j]=='B'&&!chk[i][j]&&!chk[i][j-1]&&!chk[i+1][j]){
        chk[i][j]=chk[i][j-1]=chk[i+1][j]=1;
      }
    }
  }
  for(int i=0;i<n;i++){
    for(int j=0;j<=i;j++){
      if(!chk[i][j])return!(cout<<0);
    }
  }
  cout<<1;
}
