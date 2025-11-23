#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 MOD = 1000000007;

int64 modpow(int64 a, int64 e) {
    int64 r = 1 % MOD;
    while (e) {
        if (e & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> P(N+1);
    for (int i = 1; i <= N; ++i) cin >> P[i];

    // If DFS must start at node 1 but P[1] != 1, there is no graph.
    if (P[1] != 1) {
        cout << 0 << "\n";
        return 0;
    }

    // Precompute powers of two up to N.
    vector<int64> pow2(N+1);
    pow2[0] = 1;
    for (int i = 1; i <= N; ++i) pow2[i] = (pow2[i-1] * 2) % MOD;
    int64 inv2 = (MOD + 1) / 2; // modular inverse of 2

    // cnt[i][j] = number of positions x in [i..j] with P[x] >= P[i]
    vector<vector<int>> cnt(N+2, vector<int>(N+2, 0));
    for (int i = 1; i <= N; ++i) {
        int c = 0;
        for (int j = i; j <= N; ++j) {
            if (P[j] >= P[i]) ++c;
            cnt[i][j] = c;
        }
    }

    // dp[l][r], M[i][j], S[i][j]
    vector<vector<int64>> dp(N+2, vector<int64>(N+2, 0));
    vector<vector<int64>> M(N+2, vector<int64>(N+2, 0));
    vector<vector<int64>> S(N+2, vector<int64>(N+2, 0));

    // base
    for (int i = 1; i <= N; ++i) dp[i][i] = 1;

    // Loop: build intervals of increasing length.
    // We'll compute M and S for intervals of length = 1..N-1, then set dp for intervals of length+1.
    for (int length = 1; length <= N; ++length) {
        // compute M[i][j] for intervals of this length (i..j where j=i+length-1)
        for (int i = 1; i + length - 1 <= N; ++i) {
            int j = i + length - 1;
            M[i][j] = dp[i][j] * pow2[ cnt[i][j] ] % MOD;
        }

        // compute S[i][j] for intervals of this length
        for (int i = 1; i + length - 1 <= N; ++i) {
            int j = i + length - 1;
            int64 sum = 0;
            for (int t = i; t <= j; ++t) {
                int64 term = M[i][t] * inv2 % MOD; // one block contributes a factor 1/2
                if (t == j) {
                    sum += term;
                    if (sum >= MOD) sum -= MOD;
                } else {
                    // we may only continue partition if next block root's label is larger
                    if (P[t+1] > P[i]) {
                        term = (term * S[t+1][j]) % MOD;
                        sum += term;
                        if (sum >= MOD) sum -= MOD;
                    }
                }
            }
            S[i][j] = sum;
        }

        // set dp for intervals of size length+1: dp[l][r] = S[l+1][r]
        if (length + 1 <= N) {
            for (int l = 1; l + length <= N; ++l) {
                int r = l + length;
                dp[l][r] = S[l+1][r] % MOD;
            }
        }
    }

    cout << dp[1][N] % MOD << "\n";
    return 0;
}
