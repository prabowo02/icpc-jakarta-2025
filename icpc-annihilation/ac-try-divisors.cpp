#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    int n;
    cin >> n;

    vector<int> a(n);
    for (auto &i : a) cin >> i;

    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());

    const auto tryDivisor = [&](int x) {
        if (x == 1) return;
        
        bool ok = true;
        for (auto i : a) if ((i % x) != 0) { ok = false; break; }
        if (ok) {
            cout << "1\n";
            cout << x << " 1\n";
            exit(0);
        }
    };

    for (int i = 1; i*i <= a[0]; i++) {
        if (!(a[0] % i)) {
            tryDivisor(i);
            tryDivisor(a[0] / i);
        }
    }

    cout << "2\n";
    cout << "4 2\n";
    cout << "2 1\n";
}
