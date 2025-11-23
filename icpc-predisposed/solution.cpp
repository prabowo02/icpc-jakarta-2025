#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll Mod = 998'244'353;

ll mul(ll x, ll y) { return (x * y) % Mod; }
ll exp(ll x, ll y) {
    ll ret = 1;
    for (; y; y >>= 1, x = mul(x, x)) if (y & 1ll) ret = mul(ret, x);
    return ret;
}

int main() {
    ll n, m, q;
    cin >> n >> m >> q;
    cout << exp(m, n-q) << "\n";
}
