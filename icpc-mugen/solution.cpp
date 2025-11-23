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

vector<int> zFunction(const string &str) {
    int n = str.length();
    vector<int> z(n);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i < r) {
            z[i] = min(r - i, z[i - l]);
        }
        while (i + z[i] < n && str[z[i]] == str[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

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
        auto zf_st = zFunction(s[i] + "#" + t);
        auto zf_ts = zFunction(t + "#" + s[i]);
        int si_len = s[i].length();

        // case 1: entire s[i] is included in t, but s[i] != t

        // calc Z-function of s[i] + # + t
        // if Z of right part is |s[i]| but not |t|, then it's valid
        for (int j = si_len + 1; j <= si_len + t_len; j++) {
            if (zf_st[j] == si_len && zf_st[j] < t_len) {
                n_jumps[j - si_len - 1][j - 1]++;
            }
        }

        // case 2: a proper suffix of s[i] is a proper prefix of t
        
        // calc Z-function of t + # + s[i]
        // if Z of right part jumps to the end and it's not the entire t
        // then it's valid
        for (int j = t_len + 2; j <= t_len + si_len; j++) {
            if (j + zf_ts[j] == t_len + si_len + 1 && zf_ts[j] < t_len) {
                n_jumps[0][zf_ts[j]]++;
            }
        }

        // case 3: a proper prefix of s[i] is a proper suffix of t

        // calc Z-function of s[i] + # + t
        // if Z of right part jumps until the end and it's not the entire s[i]
        // then it's valid
        for (int j = si_len + 2; j <= si_len + t_len; j++) {
            if (j + zf_st[j] == si_len + t_len + 1 && zf_st[j] < si_len) {
                n_jumps[t_len - zf_st[j]][t_len]++;
            }
        }

        // case 4: entire t is included in s[i]
        
        // calc Z-function of t + # + s[i]
        // if Z of right part is |t|, then it's included in s[i]
        for (int j = t_len + 1; j <= t_len + si_len; j++) {
            if (zf_ts[j] == t_len) {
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
