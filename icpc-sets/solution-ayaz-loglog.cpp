#include <bits/stdc++.h>
using namespace std;

const int N = 5005;

vector<int> adj[N];
int n, m;

void read() {
    scanf("%d %d", &n, &m);
    if (!(1 <= n && n <= 5000)) {
        exit(0);
    }
    if (!(0 <= m && m <= 200000)) {
        exit(0);
    }
    for (int i = 0 ; i < m ; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (!(1 <= u && u <= n)) exit(0);
        if (!(1 <= v && v <= n)) exit(0);

        adj[u].push_back(v);
        adj[v].push_back(u);
    }
}

set<int> findS2() {
    set<int> s2;
    set<int> banned;
    vector<set<int>> adjNotInBanned(n+1);
    priority_queue<pair<int, int>> pq;

    for (int i = 1 ; i <= n ; i++) {
        for (int j : adj[i]) {
            adjNotInBanned[i].insert(j);
        }

        pq.push({-(int)adjNotInBanned[i].size(), i});
    }

    while (!pq.empty()) {
        auto [x, u] = pq.top();
        pq.pop();

        if (-x != adjNotInBanned[u].size()) {
            continue;
        }
        if (banned.count(u) || s2.count(u)) {
            continue;
        }

        s2.insert(u);

        for (int v : adjNotInBanned[u]) {
            banned.insert(v);
            for (int v2 : adjNotInBanned[v]) {
                if (u == v2) continue;

                adjNotInBanned[v2].erase(v);
                pq.push({-(int)adjNotInBanned[v2].size(), v2});    
            }
            adjNotInBanned[v].clear();
        }
        adjNotInBanned[u].clear();
    }

    return s2;
}

set<int> findS1(int p) {
    vector<set<int>> adjActive(n+1);
    priority_queue<pair<int, int>> pq;

    for (int i = 1 ; i <= n ; i++) {
        for (int j : adj[i]) {
            adjActive[i].insert(j);
        }

        pq.push({-(int)adjActive[i].size(), i});
    }

    while (!pq.empty()) {
        auto [x, u] = pq.top();
        pq.pop();

        if (-x != adjActive[u].size()) {
            continue;
        }
        if (adjActive[u].size() >= p) {
            continue;
        }

        for (int v : adjActive[u]) {
            adjActive[v].erase(u);
            pq.push({-(int)adjActive[v].size(), v}); 
        }
        adjActive[u].clear();
    }

    set<int> s1;
    for (int i = 1 ; i <= n ; i++) {
        // printf("%d:", i);
        // for (int j : adjActive[i]) printf(" %d", j);
        // printf("\n");
        if (adjActive[i].size() >= p) {
            s1.insert(i);
        }
    }

    return s1;
}

void work() {
    int lo = 0, hi = n-1;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        set<int> s1 = findS1(mid);
        if (s1.empty()) {
            hi = mid-1;
        } else {
            lo = mid;
        }
    }

    set<int> s1 = findS1(lo);
    set<int> s2 = findS2();

    int p = lo;
    int q = s2.size();

    printf("%d %d\n", p, q);

    printf("%d", (int)s1.size());
    for (int v : s1) printf(" %d", v);
    printf("\n");

    printf("%d", (int)s2.size());
    for (int v : s2) printf(" %d", v);
    printf("\n");
}

int main() {
    read();
    work();
    return 0;
}
