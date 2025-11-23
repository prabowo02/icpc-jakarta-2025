/*
 * Ashar Fuadi, 2024
 */

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;
const ll HALF = 499122177;

const int MAXN = 100000;
const int MAXP = 200000;

int N;
ll powHalf[MAXN+1];
ll sumPowHalf[MAXN+1];
vector<vector<int>> mp[MAXP+1];
set<int> visited[2];

ll mul(int lo, int hi, bool edge) {
    ll sum = (sumPowHalf[hi] - sumPowHalf[lo-1] + MOD) % MOD;
    if (edge) {
        (sum += powHalf[hi]) %= MOD;
    }
    return sum;
}

ll cross(int c, int l1, int l2, int r1, int r2) {
    return mul(r1-c+1, r2-c+1, r2 == N) * mul(c-l2+1, c-l1+1, l1 == 1) % MOD;
}

int main() {
    cin >> N;
    
    powHalf[0] = 1;
    sumPowHalf[0] = 0;
    for (int i = 1; i <= N; i++) {
        powHalf[i] = powHalf[i-1] * HALF % MOD;
        sumPowHalf[i] = (sumPowHalf[i-1] + powHalf[i]) % MOD;
    }

    for (int r = 0; r < 2; r++) {
        for (int c = 1; c <= N; c++) {
            int p;
            cin >> p;
            if (mp[p].empty()) {
                mp[p].push_back(vector<int>());
                mp[p].push_back(vector<int>());
            }
            mp[p][r].push_back(c);
        }
    }

    ll res = 0;
    for (int r = 0; r < 2; r++) {
        visited[r].insert(0);
        visited[r].insert(N+1);
    }

    for (int p = MAXP; p >= 1; p--) {
        if (mp[p].empty()) {
            continue;
        }
        for (int r = 0; r < 2; r++) {
            for (int c : mp[p][r]) {
                auto it = visited[r].lower_bound(c);
                int b = *it-1;
                it--;
                int a = *it+1;

                it = visited[1-r].lower_bound(c);
                int y = *it;
                it--;
                int x = *it;

                if (y > b) {
                    y = x;
                }
                if (x < a) {
                    x = y;
                }

                if (a <= x && x <= y && y <= b) {
                    ll contrib = 0;
                    if (x <= c) {
                        if (c > y) {
                            (contrib += cross(c, a, y, c, b)) %= MOD;
                        } else {
                            (contrib += cross(c, a, x, c, b)) %= MOD;
                        }
                    }
                    if (c <= y) {
                        if (x > c) {
                            (contrib += cross(c, a, c, x, b)) %= MOD;
                        } else {
                            (contrib += cross(c, a, c, y, b)) %= MOD;
                        }
                    }
                    if (x <= c && c <= y) {
                        (contrib += MOD - cross(c, a, x, y, b)) %= MOD;
                    }
                    (res += p * contrib % MOD) %= MOD;
                }
                visited[r].insert(c);
            }
            for (int c : mp[p][r]) {
                visited[r].erase(c);
            } 
        }
        for (int r = 0; r < 2; r++) {
            for (int c : mp[p][r]) {
                visited[r].insert(c);
            } 
        }
    }
    cout << (res * HALF % MOD) << endl;
}