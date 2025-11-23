#include <bits/stdc++.h>
#include <tcframe/spec.hpp>
using namespace std;
using namespace tcframe;

const int MAXN = 1e5;
const int MAXP = 2e5;

class ProblemSpec : public BaseProblemSpec {
protected:
  int N;
  vector<vector<int>> P;

  int res;

public:
  void InputFormat() {
    LINE(N);
    GRID(P) % SIZE(2, N);
  }

  void OutputFormat() {
    LINE(res);
  }

  void Constraints() {
    CONS(between(N, 1, MAXN));
    CONS(allBetween(P, 1, MAXP));
  }

  void Subtask1() {}
private:
  bool between(int x, int l, int r) {
    return l <= x && x <= r;
  }
  bool allBetween(vector<vector<int> > &v, int l, int r) {
    for (auto &a: v) {
      for (auto &b: a) {
        if (!between(b, l, r)) return false;
      }
    }
    return true;
  }
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
public:
  void SampleTestCase1() {
    Subtasks({1});
    Input({
      "3",
      "8 4 5",
      "5 4 8"
    });
    Output({
      "249561092"
    });
  }

  void SampleTestCase2() {
    Subtasks({1});
    Input({
      "5",
      "10 20 5 8 5",
      "5 20 7 5 8"
    });
    Output({
      "811073541"
    });
  }

  void BeforeTestCase() {
    P.clear();
  }

  void AfterTestCase() {
    if (rnd.nextInt(2)) swap(P[0], P[1]);
  }

  void TestGroup1() {
    Subtasks({1});
    CASE(N = 1, P = {{1}, {1}});
    CASE(N = 1, P = {{MAXP - 1}, {MAXP}});
    CASE(N = 1, P = {{MAXP}, {MAXP - 1}});
    CASE(N = 2, P = {{10, 10}, {10, 10}});
    CASE(N = 2, P = {{20, 10}, {10, 10}});
    CASE(N = 2, P = {{10, 20}, {10, 10}});
    CASE(N = 2, P = {{20, 20}, {10, 10}});
    CASE(N = 2, P = {{20, 10}, {20, 10}});
    CASE(N = 2, P = {{20, 10}, {10, 20}});
    CASE(N = 2, P = {{20, 20}, {20, 10}});
    CASE(N = 2, P = {{20, 20}, {10, 20}});

    CASE(N = 9, P = {
      {7, 3, 9, 7, 5, 2, 9, 3, 7},
      {9, 4, 4, 4, 8, 4, 4, 4, 9}
    });

    CASE(N = 14, P = {
      {1, 1, 7, 3, 9, 7, 5, 2, 9, 3, 7, 1, 1, 1},
      {1, 1, 9, 4, 4, 4, 8, 4, 4, 4, 9, 1, 1, 1}
    });

    CASE(N = 30, P = {
      {8, 1, 1, 5, 9, 5, 5, 6, 6, 5, 6, 7, 7, 6, 4, 6, 2, 7, 4, 6, 2, 1, 6, 9, 4, 3, 10, 10, 10, 7},
      {7, 8, 7, 4, 10, 2, 9, 7, 8, 4, 4, 5, 4, 9, 3, 1, 5, 8, 10, 10, 10, 6, 2, 2, 1, 4, 9, 2, 6, 2}
    });

    CASE(N = 30, P = {
      {8, 1, 1, 5, 9, 5, 5, 6, 6, 5, 6, 7, 7, 6, 4, 6, 2, 7, 4, 6, 2, 1, 6, 9, 4, 3, 10, 10, 10, 7},
      {7, 8, 7, 4, 10, 2, 9, 7, 8, 4, 4, 5, 4, 9, 3, 1, 5, 8, 10, 10, 10, 6, 2, 2, 1, 4, 9, 2, 6, 2}
    });

    CASE(N = 30, P = {
      {15, 15, 23, 11, 7, 27, 14, 27, 15, 25, 8, 27, 27, 12, 28, 17, 23, 18, 1, 22, 19, 24, 7, 17, 9, 28, 6, 7, 18, 13},
      {14, 2, 6, 30, 28, 25, 8, 4, 24, 11, 1, 17, 6, 9, 25, 4, 17, 18, 20, 7, 13, 19, 14, 21, 4, 25, 6, 14, 28, 21}
    });

    CASE(N = MAXN, P = {gen({MAXP - 1, MAXP}), gen({MAXP - 1, MAXP})});
    CASE(N = MAXN, P = {gen({MAXP - 1, MAXP - 1, MAXP}), gen({MAXP - 1, MAXP - 1, MAXP})});
    CASE(N = MAXN, P = {genRand(MAXP - 2, MAXP - 1), genRand(MAXP - 1, MAXP)});
    CASE(N = MAXN, P = {genRand(MAXP - 3, MAXP - 2), genRand(MAXP - 1, MAXP)});
    CASE(N = MAXN, P = {genRand(MAXP - 10, MAXP), genRand(MAXP - 10, MAXP)});
    CASE(N = MAXN, P = {genRand(MAXP - 20, MAXP - 10), genRand(MAXP - 10, MAXP)});
    CASE(N = MAXN, P = {genRand(MAXP - 20, MAXP - 5), genRand(MAXP - 10, MAXP)});
    CASE(N = MAXN, P = {genRand(1, MAXP / 2), genRand(MAXP / 2 + 1, MAXP)});
    CASE(N = MAXN, P = {genRand(MAXP - 1, MAXP - 1), genRand(MAXP, MAXP)});

    CASE(N = MAXN, P = {genRand(1, MAXP / 2, true), genRand(MAXP / 2 + 1, MAXP, true)});
    CASE(N = MAXN, P = {genRand(1, MAXP / 2, true), genRand(MAXP / 2 + 1, MAXP, true)}, randomSwap(50));

    CASE(N = MAXN, P = {increasing(1, MAXP / 2), increasing(MAXP / 2 + 1, MAXP)});
    CASE(N = MAXN, P = {increasing(1, MAXP), increasing(1, MAXP)});
    CASE(N = MAXN, P = {increasing(1, MAXP / 2, true), increasing(MAXP / 2 + 1, MAXP, true)});
    CASE(N = MAXN, P = {increasing(1, MAXP, true), increasing(1, MAXP, true)});
    CASE(N = MAXN, P = {increasing(1, MAXP / 2), increasing(MAXP / 2 + 1, MAXP)}, randomSwap());
    CASE(N = MAXN, P = {increasing(1, MAXP), increasing(1, MAXP)}, randomSwap());

    CASE(N = MAXN, P = {decreasing(1, MAXP / 2), decreasing(MAXP / 2 + 1, MAXP)});
    CASE(N = MAXN, P = {decreasing(1, MAXP), decreasing(1, MAXP)});
    CASE(N = MAXN, P = {decreasing(1, MAXP / 2, true), decreasing(MAXP / 2 + 1, MAXP, true)});
    CASE(N = MAXN, P = {decreasing(1, MAXP, true), decreasing(1, MAXP, true)});
    CASE(N = MAXN, P = {decreasing(1, MAXP / 2), decreasing(MAXP / 2 + 1, MAXP)}, randomSwap());
    CASE(N = MAXN, P = {decreasing(1, MAXP), decreasing(1, MAXP)}, randomSwap());

    CASE(N = MAXN, P = {increasing(1, MAXP / 2), decreasing(MAXP / 2 + 1, MAXP)});
    CASE(N = MAXN, P = {increasing(1, MAXP), decreasing(1, MAXP)});
    CASE(N = MAXN, P = {increasing(1, MAXP / 2), decreasing(MAXP / 2 + 1, MAXP)}, randomSwap());
    CASE(N = MAXN, P = {increasing(1, MAXP), decreasing(1, MAXP)}, randomSwap());

    CASE(N = MAXN, P = {bitonic(1, MAXP / 2), bitonic(MAXP / 2 + 1, MAXP)});
    CASE(N = MAXN, P = {bitonic(1, MAXP), bitonic(1, MAXP)});
    CASE(N = MAXN, P = {bitonic(1, MAXP / 2, true), bitonic(MAXP / 2 + 1, MAXP, true)});
    CASE(N = MAXN, P = {bitonic(1, MAXP, true), bitonic(1, MAXP, true)});
    CASE(N = MAXN, P = {bitonic(1, MAXP / 2), bitonic(MAXP / 2 + 1, MAXP)}, randomSwap());
    CASE(N = MAXN, P = {bitonic(1, MAXP), bitonic(1, MAXP)}, randomSwap());

    CASE(N = MAXN, P = {fengShui(1, MAXP / 2), fengShui(MAXP / 2 + 1, MAXP)});
    CASE(N = MAXN, P = {fengShui(1, MAXP), fengShui(1, MAXP)});
    CASE(N = MAXN, P = {fengShui(1, MAXP / 2, true), fengShui(MAXP / 2 + 1, MAXP, true)});
    CASE(N = MAXN, P = {fengShui(1, MAXP, true), fengShui(1, MAXP, true)});
    CASE(N = MAXN, P = {fengShui(1, MAXP / 2), fengShui(MAXP / 2 + 1, MAXP)}, randomSwap());
    CASE(N = MAXN, P = {fengShui(1, MAXP), fengShui(1, MAXP)}, randomSwap());

    CASE(N = rnd.nextInt(3, MAXN), P = {genRand(1, MAXP), genRand(1, MAXP)});
    CASE(N = rnd.nextInt(MAXN - 10, MAXN - 1), P = {genRand(1, MAXP), genRand(1, MAXP)});
    CASE(N = MAXN, P = {genRand(1, MAXP), genRand(1, MAXP)});
  }

  vector<int> gen(vector<int> pool) {
    vector<int> ret(N);
    for (auto &x: ret) x = pool[rnd.nextInt(pool.size())];
    return ret;
  }

  vector<int> genRand(int l, int r, bool distinct = false) {
    vector<int> ret(N);
    if (distinct) {
      assert(r - l + 1 >= N);
      vector<int> pool;
      for (int i = l; i <= r; i++) pool.push_back(i);
      rnd.shuffle(pool.begin(), pool.end());
      for (int i = 0; i < N; i++) ret[i] = pool[i];
    }
    for (auto &x: ret) x = rnd.nextInt(l, r);
    return ret;
  }

  vector<int> increasing(int l, int r, bool distinct = false) {
    vector<int> ret = genRand(l, r, distinct);
    sort(ret.begin(), ret.end());
    return ret;
  }

  vector<int> decreasing(int l, int r, bool distinct = false) {
    vector<int> ret = increasing(l, r, distinct);
    reverse(ret.begin(), ret.end());
    return ret;
  }

  vector<int> bitonic(int l, int r, int k = -1, bool distinct = false) {
    vector<int> pool = genRand(l, r, distinct);
    if (k == -1) k = rnd.nextInt(N);
    vector<int> idx;
    for (int i = 0; i < N; i++) idx.push_back(i);
    rnd.shuffle(idx.begin(), idx.end());
    vector<int> inc, dec;
    for (int i = 0; i < N; i++) {
      if (i < k) inc.push_back(pool[idx[i]]);
      else dec.push_back(pool[idx[i]]);
    }
    sort(inc.begin(), inc.end());
    sort(dec.begin(), dec.end());
    reverse(dec.begin(), dec.end());
    vector<int> ret;
    for (auto &x: inc) ret.push_back(x);
    for (auto &x: dec) ret.push_back(x);
    return ret;
  }

  vector<int> fengShui(int l, int r, int k = -1, bool distinct = false) {
    vector<int> pool = genRand(l, r, distinct);
    if (k == -1) k = rnd.nextInt(N);
    vector<int> idx;
    for (int i = 0; i < N; i++) idx.push_back(i);
    rnd.shuffle(idx.begin(), idx.end());
    vector<int> inc, dec;
    for (int i = 0; i < N; i++) {
      if (i < k) inc.push_back(pool[idx[i]]);
      else dec.push_back(pool[idx[i]]);
    }
    sort(inc.begin(), inc.end());
    sort(dec.begin(), dec.end());
    reverse(dec.begin(), dec.end());
    vector<int> ret;
    for (auto &x: dec) ret.push_back(x);
    for (auto &x: inc) ret.push_back(x);
    return ret;
  }

  void randomSwap(int prob = 10) {
    for (int i = 0; i < N; i++) {
      int toss = rnd.nextInt(100);
      if (toss < prob) swap(P[0][i], P[1][i]);
    }
  }
};