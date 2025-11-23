#include <vector>

#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll Mod = 998'244'353;

ll add(ll x, ll y) { return (x + y) % Mod; }
ll mul(ll x, ll y) { return (x * y) % Mod; }
ll exp(ll x, ll y) {
    ll ret = 1;
    for (; y; y >>= 1, x = mul(x, x)) if (y & 1ll) ret = mul(ret, x);
    return ret;
}
ll inv(ll x) { return exp(x, Mod - 2); }

const int MX = 5'023;

string t;
int t_len;
int k;
string s[MX];

ll n_jumps[MX][MX];  // can use a string to jump from index i -> j in t
ll dp[MX];

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    auto start = clock();

    cin >> t;
    cin >> k;
    for (int i = 1; i <= k; i++) cin >> s[i];

    t_len = t.length();

    ll ans = 0;
    ll base_proba = inv(k);

    for (int i = 1; i <= k; i++) {
        int si_len = s[i].length();

        // case 1: entire s[i] is included in t, but s[i] != t
        if (si_len != t_len) {
            for (int l = 0; l < t_len - si_len + 1; l++) {
                bool ok = true;
                for (int j = 0; j < si_len; j++) {
                    if (t[l+j] != s[i][j]) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    n_jumps[l][l + si_len]++;
                }
            }
        }

        // case 2: a proper suffix of s[i] is a proper prefix of t
        for (int l = max(1, si_len - t_len); l < si_len; l++) {
            bool ok = true;
            for (int j = 0; j < si_len - l; j++) {
                if (s[i][l+j] != t[j]) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                int cur_len = si_len - l;
                if (cur_len < t_len) n_jumps[0][cur_len]++;
            }
        }

        // case 3: a proper prefix of s[i] is a proper suffix of t
        for (int r = 0; r < min(t_len - 1, si_len - 1); r++) {
            bool ok = true;
            for (int j = 0; j <= r; j++) {
                if (s[i][r-j] != t[t_len-1-j] ) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                int cur_len = r + 1;
                if (cur_len < t_len) n_jumps[t_len - cur_len][t_len]++;
            }
        }

        // case 4: entire t is included in s[i]
        for (int l = 0; l < si_len - t_len + 1; l++) {
            bool ok = true;
            for (int j = 0; j < t_len; j++) {
                if (t[j] != s[i][l+j]) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                ans = add(ans, base_proba);
            }
        }
    }

    dp[0] = 1;
    for (int i = 1; i <= t_len; i++) {
        dp[i] = 0;
        for (int j = 0; j < i; j++) {
            dp[i] = add(dp[i], mul(mul(n_jumps[j][i], base_proba), dp[j]));
        }
    }

    ans = add(ans, dp[t_len]);
    
    cout << ans << "\n";

    auto finish = clock();
    cerr << (double)(finish - start) / CLOCKS_PER_SEC << " seconds\n";
}
