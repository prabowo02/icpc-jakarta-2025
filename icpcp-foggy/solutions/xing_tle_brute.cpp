#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include<bits/stdc++.h>
using namespace std;

const int MAXN = 30;
const int MOD = 998244353;

int N;
int A[2][MAXN + 5];
int two[MAXN + 5];
int memo[2][MAXN + 5][MAXN + 5];

inline int mul(int x, int y) {
  return (1ll * x * y) % MOD;
}

int power(int x, int y) {
  if (y == 0) return 1;
  if (y == 1) return x % MOD;
  int temp = power(x, y / 2);
  temp = mul(temp, temp);
  if (y & 1) return mul(temp, x);
  return temp;
}

inline int query(int i, int jl, int jr) {
  if (memo[i][jl][jr] != -1) return memo[i][jl][jr];
  int ret = -1;
  for (int k = jl; k <= jr; k++) ret = max(ret, A[i][k]);
  return memo[i][jl][jr] = ret;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  memset(memo, -1, sizeof memo);

  cin >> N;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < N; j++) {
      cin >> A[i][j];
    }
  }

  int ans = 0;
  for (int mask = 0; mask < (1 << N); mask++) {
    int l = -1, r = -1;
    for (int i = 0; i < N; i++) {
      if ((mask >> i) & 1) {
        if (l == -1) l = r = i;
        else r++;
      }
      else {
        if (l != -1) {
          int a[2] = {query(0, l, r), query(1, l, r)};
          if (a[0] != a[1]) ans += min(a[0], a[1]), ans %= MOD;
        }
        l = r = -1;
      }
    }
    if (l != -1) {
      int a[2] = {query(0, l, r), query(1, l, r)};
      if (a[0] != a[1]) ans += min(a[0], a[1]), ans %= MOD;
    }
  }
  ans = (1ll * ans * power(power(2, N), MOD - 2)) % MOD;
  cout << ans << endl;
  return 0;
}