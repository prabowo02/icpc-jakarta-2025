#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll Mod = 998'244'353;

ll add(ll x, ll y, ll m) { return (x + y) % m; }
ll sub(ll x, ll y, ll m) { return (x - y + m) % m; }
ll mul(ll x, ll y, ll m) { return (x * y) % m; }
ll exp(ll x, ll y, ll m) {
    ll ret = 1;
    for (; y; y >>= 1, x = mul(x, x, m)) if (y & 1ll) ret = mul(ret, x, m);
    return ret;
}
ll inv(ll x, ll m) { return exp(x, m - 2, m); }

const int MX = 5'023;

const ll HashMod = 1'377'358'501;
const ll key     =    37'735'849;
const ll invkey  = inv(key, HashMod);

ll kpow[MX], invkpow[MX];

vector<ll> constructHash(const string &s) {
    vector<ll> ret(s.length());
    for (int i = 0; i < (int)s.length(); i++) {
        ret[i] = mul(s[i], kpow[i], HashMod);
        if (i) ret[i] = add(ret[i-1], ret[i], HashMod);
    }
    return ret;
}

ll extract(const vector<ll> &hsh, int l, int r) {
    ll t = hsh[r];
    if (l > 0) t = mul(sub(t, hsh[l-1], HashMod), invkpow[l], HashMod);
    return t;
}

string t;
int t_len;
int k;
string s[MX];

ll n_jumps[MX][MX];  // can use a string to jump from index i -> j in t
ll dp[MX];

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    auto start = clock();

    kpow[0] = invkpow[0] = 1;
    for (int i = 1; i < MX; i++) {
        kpow[i] = mul(kpow[i-1], key, HashMod);
        invkpow[i] = mul(invkpow[i-1], invkey, HashMod);
    }

    cin >> t;
    cin >> k;
    for (int i = 1; i <= k; i++) cin >> s[i];

    t_len = t.length();
    auto t_hash = constructHash(t);

    ll ans = 0;
    ll base_proba = inv(k, Mod);

    for (int i = 1; i <= k; i++) {
        auto si_hash = constructHash(s[i]);
        int si_len = s[i].length();

        // case 1: entire s[i] is included in t, but s[i] != t
        if (si_len != t_len) {
            for (int j = 0; j <= t_len - si_len; j++) {
                if (extract(t_hash, j, j+si_len-1) == si_hash.back()) {
                    n_jumps[j][j + si_len]++;
                }
            }
        }

        // case 2: a proper suffix of s[i] is a proper prefix of t
        for (int len = 1; len < min(t_len, si_len); len++) {
            ll sh = extract(si_hash, si_len-len, si_len-1);
            ll th = extract(t_hash, 0, len-1);
            if (sh == th) {
                n_jumps[0][len]++;
            }
        }

        // case 3: a proper prefix of s[i] is a proper suffix of t
        for (int len = 1; len < min(t_len, si_len); len++) {
            ll sh = extract(si_hash, 0, len-1);
            ll th = extract(t_hash, t_len-len, t_len-1);
            if (sh == th) {
                n_jumps[t_len - len][t_len]++;
            }
        }

        // case 4: entire t is included in s[i]
        for (int j = 0; j <= si_len - t_len; j++) {
            if (extract(si_hash, j, j+t_len-1) == t_hash.back()) {
                ans = add(ans, base_proba, Mod);
            }
        }
    }

    dp[0] = 1;
    for (int i = 1; i <= t_len; i++) {
        dp[i] = 0;
        for (int j = 0; j < i; j++) {
            dp[i] = add(
                dp[i],
                mul(mul(n_jumps[j][i], base_proba, Mod), dp[j], Mod),
                Mod
            );
        }
    }

    ans = add(ans, dp[t_len], Mod);

    cout << ans << "\n";

    auto finish = clock();
    cerr << (double)(finish - start) / CLOCKS_PER_SEC << " seconds\n";
}
