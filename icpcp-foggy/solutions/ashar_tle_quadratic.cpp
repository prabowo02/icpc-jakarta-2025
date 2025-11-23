#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;
const int MOD = 998244353;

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

int N;
int Pa[MAXN], Pb[MAXN];

// pos, state_a, state_b
// state_* (for a particular p):
// - 0: current row's max power is < p
// - 1: current row's max power is = p
// - 2: current row's max power is > p

int dp[MAXN][3][3];

int main() {
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> Pa[i];
    }
    for (int i = 0; i < N; i++) {
        cin >> Pb[i];
    }

    int res = 0;

    for (int p = 1; p <= 2000; p++) {
        dp[N][1][2] = dp[N][2][1] = p;

        for (int i = N-1; i >= 0; i--) {
            for (int a = 0; a < 3; a++) {
                for (int b = 0; b < 3; b++) {
                    dp[i][a][b] = 0;

                    // fog
                    if (a == 1 && b == 2 || a == 2 && b == 1) {
                        dp[i][a][b] += mul(p + dp[i+1][0][0], power(2, MOD - 2));
                    } else {
                        dp[i][a][b] += mul(dp[i+1][0][0], power(2, MOD - 2));
                    }
                    dp[i][a][b] %= MOD;

                    // no fog
                    int new_a = a;
                    if (Pa[i] == p) {
                        new_a = max(new_a, 1);
                    } else if (Pa[i] > p) {
                        new_a = 2;
                    }
                    int new_b = b;
                    if (Pb[i] == p) {
                        new_b = max(new_b, 1);
                    } else if (Pb[i] > p) {
                        new_b = 2;
                    }
                    dp[i][a][b] += mul(dp[i+1][new_a][new_b], power(2, MOD - 2)); 
                    dp[i][a][b] %= MOD;
                }
            }
        }

        res += dp[0][0][0];
        res %= MOD;
    }

    cout << res << endl;
}
