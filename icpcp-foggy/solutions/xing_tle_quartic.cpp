#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5;
const int MOD = 998244353;

int N;
int A[2][MAXN + 5];
int two[MAXN + 5];

int mul(int x, int y) {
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

int query(int i, int jl, int jr) {
  int ret = -1;
  for (int k = jl; k <= jr; k++) ret = max(ret, A[i][k]);
  return ret;
}

bool rightmost(int i, int j, int r) {
  for (int k = j + 1; k <= r; k++) if (A[i][k] == A[i][j]) return false;
  return true;
}

// brute force for each pairs (l, r) s.t. 
// 1. l <= j <= r
// 2. max(A[i][l..r]) = A[i][j]
// 3. max(A[1-i][l..r]) > A[i][j]
int contrib(int i, int j) { 
  int ret = 0;
  for (int l = 0; l <= j; l++) {
    for (int r = j; r < N; r++) {
      if (query(i, l, r) == A[i][j] && query(1 - i, l, r) > A[i][j] && rightmost(i, j, r)) {
        // l-1 and r+1 has to be fog
        int cur = 1;
        if (l > 0) cur = mul(cur, two[l - 1]);
        if (r < N - 1) cur = mul(cur, two[N - r - 2]);
        ret = (ret + cur) % MOD;
      }
    }
  }
  return ret;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);

  cin >> N;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < N; j++) {
      cin >> A[i][j];
    }
  }

  two[0] = 1;
  for (int i = 1; i < N; i++) two[i] = mul(2, two[i - 1]);

  int ans = 0;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < N; j++) {
      ans = (ans + mul(A[i][j], contrib(i, j))) % MOD;
    }
  }
  ans = (1ll * ans * power(power(2, N), MOD - 2)) % MOD;
  cout << ans << endl;
  return 0;
}