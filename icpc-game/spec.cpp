#include <tcframe/spec.hpp>
#include <bits/stdc++.h>

using namespace tcframe;
using namespace std;

const int MAXN = 200'000;
const int MAXA = 1'000'000'000;

class ProblemSpec : public BaseProblemSpec {
protected:
  int N;
  vector<int> R, C;

  string res;

  void InputFormat() {
    LINE(N);
    LINES(R, C) % SIZE(N);
  }

  void GradingConfig() {
    TimeLimit(2);
    MemoryLimit(256);
  }

  void Constraints() {
    CONS(valueOf(N).isBetween(1, MAXN));
    CONS(eachElementOf(R).isBetween(1, MAXA));
    CONS(eachElementOf(C).isBetween(1, MAXA));
    CONS(differentPairs(R, C));
  }

  void Subtask1() {
    Points(100);
  }

private:
  bool differentPairs(const vector<int> &R, const vector<int> &C) {
    vector<pair<int, int>> P(R.size());
    for (int i = 0; i < R.size(); ++i) {
      P[i] = {R[i], C[i]};
    }
    sort(P.begin(), P.end());
    return unique(P.begin(), P.end()) == P.end();
  }
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
  void SampleTestCase1() {
    Subtasks({1});
    Input({
      "4",
      "1 2",
      "1 3",
      "2 2",
      "2 3",
    });
    Output({
      "Kita",
    });
  }

  void SampleTestCase2() {
    Subtasks({1});
    Input({
      "1",
      "8 8",
    });
    Output({
      "Kita",
    });
  }

  void SampleTestCase3() {
    Subtasks({1});
    Input({
      "2",
      "2 4",
      "4 2",
    });
    Output({
      "Kami",
    });
  }

  void BeforeTestCase() {
    R.clear(); C.clear();
  }

  void AfterTestCase() {
  }

  void TestGroup1() {
    Subtasks({1});

    CASE(N = 1; R = {1}; C = {1}); // First
    CASE(N = 2; R = {1, 1}; C = {1, 2}); // Second
    CASE(N = 58; for (int i = 0; i < 29; ++i) {
      R.push_back(1 << i); C.push_back(1 << 29);
    }; for (int i = 0; i < 29; ++i) {
      R.push_back(1 << 29); C.push_back(1 << i);
    }); // Second

    CASE(N = MAXN - 2; for (int i = 0; i < N; ++i) {
      R.push_back(rndWithCtz(0)); C.push_back(rndWithCtzAtLeast(0));
      if (rnd.nextInt(2)) swap(R.back(), C.back());
    }); // Second
    CASE(N = MAXN - 2; for (int i = 0; i < N - 2; ++i) {
      R.push_back(rndWithCtz(0)); C.push_back(rndWithCtzAtLeast(0));
      if (rnd.nextInt(2)) swap(R.back(), C.back());
    } R.push_back(rndWithCtz(20)); C.push_back(rndWithCtzAtLeast(21));
    R.push_back(rndWithCtzAtLeast(22)); C.push_back(rndWithCtz(21))); // First

    CASE(N = 100; for (int i = 0; i < N; ++i) {
      R.push_back(rndWithCtz(20)); C.push_back(rndWithCtzAtLeast(20));
      if (rnd.nextInt(2)) swap(R.back(), C.back());
    }); // Second
    CASE(N = 100; for (int i = 0; i < N - 2; ++i) {
      R.push_back(rndWithCtz(20)); C.push_back(rndWithCtzAtLeast(20));
      if (rnd.nextInt(2)) swap(R.back(), C.back());
    } R.push_back(rndWithCtz(0)); C.push_back(rndWithCtzAtLeast(1));
    R.push_back(rndWithCtzAtLeast(2)); C.push_back(rndWithCtz(1))); // First

    CASE(N = 15 * 13000; for (int i = 0; i < N; ++i) {
      R.push_back(rndWithCtz(i % 15)); C.push_back(rndWithCtzAtLeast(i % 15));
      if (rnd.nextInt(2)) swap(R.back(), C.back());
    }); // Second

    CASE(N = 256 * 256; for (int i = 1; i <= 256; ++i) for (int j = 1; j <= 256; ++j) {
      R.push_back(i); C.push_back(j);
    }); // First
    CASE(N = 256 * 256 + 2; for (int i = 1; i <= 256; ++i) for (int j = 1; j <= 256; ++j) {
      R.push_back(i); C.push_back(j);
    }; for (int i = 7; i <= 8; ++i) {
      R.push_back(1 << i); C.push_back(512 | (1 << i));
      if (rnd.nextInt(2)) swap(R.back(), C.back());
    }); // Second
    CASE(N = 256 * 256 - 2; for (int i = 1; i <= 256; ++i) for (int j = 1; j <= 256; ++j) {
      if (i >= 128 && i == j && (i & -i) == i) continue;
      R.push_back(i); C.push_back(j);
    }); // Second

    CASE(N = MAXN; for (int i = 0; i < N; ++i) {
      R.push_back(rnd.nextInt(1, MAXA)), C.push_back(rnd.nextInt(1, MAXA));
    }); // Most likely first
  }

private:

  int rndWithCtz(int k, int maxa=MAXA) {
    int ret = maxa + 1;
    while (ret > maxa) {
      ret = rnd.nextInt(1, maxa) & ~((1 << k) - 1) | (1 << k); 
    }
    return ret;
  }

  int rndWithCtzAtLeast(int k, int maxa=MAXA) {
    return rnd.nextInt(1, maxa) & ~((1 << k) - 1);
  }
};
