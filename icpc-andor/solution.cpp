#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
	cin.tie(0) -> sync_with_stdio(0);
	ll n, a, b; cin >> n >> a >> b;
	if (a != b) {cout << "NO\n"; return 0;}

	while (n % 2 == 0) n /= 2;
	
	int m0 = 100, m1 = 100;
	for (int len = 0, t = 0; n > 0; n >>= 1, len++) {
		if ((n & 1) != t) {
			if (len > 0) {
				if (n & 1) m1 = min(m1, len);
				else m0 = min(m0, len);
			}
			len = 0; t = (n & 1);
		}
	}

	if (m0 == 1 && m1 == 1) cout << "NO\n";
	else cout << "YES\n";
}