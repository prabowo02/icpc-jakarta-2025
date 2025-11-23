#include <bits/stdc++.h>
using namespace std;

int main() {
  int N, M, K, Q;
  scanf("%d %d %d %d", &N, &M, &K, &Q);

  vector<set<pair<int, int>>> adj(N);
  for (int j = 0; j < M; ++j) {
    int U, V, W;
    scanf("%d %d %d", &U, &V, &W);
    --U, --V, --W;

    adj[U].insert({V, W});
  }

  set<int> visited;
  visited.insert(0);

  while (Q--) {
    int t;
    scanf("%d", &t);

    if (t == 1) {
      int u, v, w;
      scanf("%d %d %d", &u, &v, &w);
      --u, --v, --w;

      adj[u].insert({v, w});
    } else if (t == 2) {
      int u, v, w;
      scanf("%d %d %d", &u, &v, &w);
      --u, --v, --w;

      adj[u].erase({v, w});
    } else if (t == 3) {
      int w;
      scanf("%d", &w);
      --w;

      vector<int> toAdd;
      for (int u : visited) {
        vector<int> toErase;
        for (auto [v, company] : adj[u]) {
          if (company == w) {
            toErase.push_back(v);
            toAdd.push_back(v);
          }
        }
        for (int v : toErase) {
          adj[u].erase({v, w});
        }
      }
      for (int v : toAdd) {
        visited.insert(v);
      }

      printf("%d\n", (int) visited.size());
    }
  }
}
