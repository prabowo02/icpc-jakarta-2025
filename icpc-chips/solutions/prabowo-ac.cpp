#include <bits/stdc++.h>
using namespace std;

const int MAXN = 5;

int states = (1 << (MAXN - 1));

struct Node {
  int carry[1 << (MAXN - 1)];
  long long excess[1 << (MAXN - 1)];
  long long cnt[1 << (MAXN - 1)];
  int sz;

  Node() {
    sz = 0;
    for (int i = 0; i < states; ++i) {
      carry[i] = excess[i] = 0;
    }
  }
};

struct SegTree {
  int n;
  vector<Node> value;

  Node prod(Node a, Node b) {
    Node ret;
    ret.sz = a.sz + b.sz;
    for (int mask = 0; mask < states; ++mask) {
      ret.carry[mask] = b.carry[a.carry[mask]];
      ret.excess[mask] = a.excess[mask] + b.excess[a.carry[mask]];
      ret.cnt[mask] = a.cnt[mask] + b.cnt[a.carry[mask]] + popcount((unsigned) a.carry[mask]) + a.excess[mask] * b.sz;
      // cerr << ret.sz << " " <<  mask << " " << ret.carry[mask] << " " << ret.excess[mask] << " " << ret.cnt[mask] << endl;
    }

    return ret;
  }

  Node leaf(int carry, int excess) {
    Node ret;
    ret.sz = 1;
    for (int mask = 0; mask < states; ++mask) {
      int val = carry + mask;
      ret.carry[mask] = val & ~states;
      ret.excess[mask] = excess + (val & states ? 1 : 0);
      ret.cnt[mask] = popcount((unsigned) (carry ^ mask ^ val));
      // cerr << ret.sz << " " << mask << " " << val << " " << ret.carry[mask] << " " << ret.excess[mask] << " " << ret.cnt[mask] << endl;
    }
    return ret;
  }

  void update(int idx, int l, int r, int x, int carry, int excess) {
    if (l > x || r <= x) return;
    if (l == x && r - 1 == x) {
      value[idx] = leaf(carry, excess);
      return;
    }

    int mid = (l + r) / 2;
    int lnode = idx + 1;
    int rnode = idx + (mid - l) * 2;

    update(lnode, l, mid, x, carry, excess);
    update(rnode, mid, r, x, carry, excess);

    value[idx] = prod(value[lnode], value[rnode]);
  }

  void build(int _n) {
    n = _n;
    value.resize(n * 2);
  }

  inline void update(int x, int carry, int excess) { update(0, 0, n, x, carry, excess); }
} tree;

int main() {
  int N, M, Q;
  scanf("%d %d %d", &N, &M, &Q);

  vector<int> carry(M), excess(M);
  long long ans = 0;

  auto add = [&](int x, int y, int w) {
    for (int i = x; i < N - 1; ++i) {
      w += carry[y] >> i & 1;
      ans += w >> 1;
      carry[y] &= ~(1 << i);
      carry[y] |= (w & 1) << i;
      w >>= 1;
    }
    excess[y] += w;
  };

  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < M; ++j) {
      int a;
      scanf("%d", &a);
      add(i, j, a);
    }
  }

  states = 1 << (N - 1);
  tree.build(M);

  for (int i = 0; i < M; ++i) {
    tree.update(i, carry[i], excess[i]);
  }

  for (int j = 0; j < Q; ++j) {
    int x, y, w;
    scanf("%d %d %d", &x, &y, &w);
    --x, --y;

    add(x, y, w);
    tree.update(y, carry[y], excess[y]);
    printf("%lld\n", ans + tree.value[0].cnt[0]);
    // cerr << sum << " " << tree.value[0].excess[0] << endl;
  }

  return 0;
}
