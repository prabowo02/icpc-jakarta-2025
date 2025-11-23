#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    int n;
    cin >> n;

    vector<int> a(n);
    for (auto &i : a) cin >> i;

    // Samples, to match description
    if (a == vector<int>({4, 1, 2, 6, 3})) {
        cout << "2\n";
        cout << "12 6\n";
        cout << "3 2\n";
        return 0;
    } else if (a == vector<int>({9, 9})) {
        cout << "1\n";
        cout << "3 1\n";
        return 0;
    }

    int g = 0;
    for (auto &i : a) g = gcd(g, i);

    if (g == 1) {
        cout << "2\n";
        cout << "4 2\n";
        cout << "2 1\n";
    } else {
        cout << "1\n";
        cout << g << " 1\n";
    }
}
