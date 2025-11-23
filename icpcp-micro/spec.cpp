#include<tcframe/spec.hpp>
#include<bits/stdc++.h>

using namespace std;
using namespace tcframe;

const int MAXN = 300000;
const int MAXM = 300000;

class ProblemSpec : public BaseProblemSpec {
protected:
  int N, M;
  vector<int> A;

  long long ANS;

  void InputFormat() {
    LINE(N, M);
    LINE(A % SIZE(N));
  }

  void OutputFormat() {
    LINE(ANS);
  }

  void Constraints() {
    CONS(1 <= N && N <= MAXN);
    CONS(1 <= M && M <= MAXM);
    CONS(allBetween(A, 1, M));
  }

  void Subtask1() {}

private:
  bool allBetween(vector<int> arr, int l, int r) {
    for (auto k : arr)
      if (!(l <= k && k <= r)) return false;
    return true;
  }
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
  void SampleTestCase1() {
    Subtasks({1});
    Input({
      "5 4",
      "3 2 1 3 2"
    });
    Output({
      "13"
    });
  }

  void SampleTestCase2() {
    Subtasks({1});
    Input({
      "3 3",
      "1 1 1"
    });
    Output({
      "2"
    });
  }

  void BeforeTestCase() {
    A.clear();
  }

  void AfterTestCase() {
    vector<int> perm;
    perm.resize(M + 1);
    iota(perm.begin(), perm.end(), 0);
    rnd.shuffle(perm.begin() + 1, perm.end());
    for (int i = 0; i < N; i++) {
      A[i] = perm[A[i]];
    }
  }

  void TestGroup1() {
    Subtasks({1});

    CASE(N = 1; M = 1; random(N, M));
    CASE(N = 3; M = 2; permute(N, M));
  
    CASE(N = 50; M = 3; random(N, M));
    CASE(N = 50; M = 3; permute(N, M));

    CASE(N = rnd.nextInt(10000, 50000); M = rnd.nextInt(50, 100);
          random(N, M, firstKNumbers(sqrt(M))));
    CASE(N = rnd.nextInt(10000, 50000); M = rnd.nextInt(50, 100);
          random(N, M, firstKNumbers(M)));
    CASE(N = rnd.nextInt(10000, 50000); M = rnd.nextInt(1000, 2000);
          permute(N, M, firstKNumbers(sqrt(M))));
    CASE(N = rnd.nextInt(10000, 50000); M = rnd.nextInt(1000, 2000);
          permute(N, M, firstKNumbers(M)));

    CASE(N = MAXN; M = 1; random(N, M));
    CASE(N = MAXN; M = 2; permute(N, M));

    for (int m: {10, (int)(sqrt(MAXM)), MAXM / 2}) {
      CASE(N = MAXN; M = m; random(N, M));
      CASE(N = MAXN; M = m; permute(N, M));
      for (int k: {4, (int)sqrt(m), m}) {
        CASE(N = MAXN; M = m; random(N, M, firstKNumbers(k)));
        CASE(N = MAXN; M = m; permute(N, M, firstKNumbers(k)));
      }
    }

    for (int k : {50, MAXN / 3, MAXN / 2, MAXN - 69, MAXN}) {
      CASE(N = MAXN; M = MAXM; random(N, M, firstKNumbers(k)));
      CASE(N = MAXN; M = MAXM; permute(N, M, firstKNumbers(k)));
    }
  
    CASE(N = MAXN; M = MAXM; random(N, 1));
    CASE(N = MAXN; M = MAXM; permute(N, 2));
    for (int m: {10, (int)(sqrt(MAXM)), MAXM / 2}) {
      CASE(N = MAXN; M = MAXM; random(N, m));
      CASE(N = MAXN; M = MAXM; permute(N, m));
      for (int k: {4, (int)sqrt(m), m}) {
        CASE(N = MAXN; M = MAXM; random(N, m, firstKNumbers(k)));
        CASE(N = MAXN; M = MAXM; permute(N, m, firstKNumbers(k)));
      }
    }

    CASE(N = MAXN; M = MAXN; random(100, 1); random(N, M, firstKNumbers(50)));
    CASE(N = MAXN; M = MAXN; random(100, 10); permute(10000, 10);
                              random(50000, 10); permute(MAXN, 10));
  }

private:
  void random(int n, int m, vector<int> pool = {}) {
    if (pool.empty()) {
      for (int i = 1; i <= m; i++) {
        pool.push_back(i);
      }
    }
    while(A.size() < n) {
      A.push_back(pool[rnd.nextInt(pool.size())]);
    }
  }

  void permute(int n, int m, const vector<int> &allow_list = {}) {
    vector<int> perm = allow_list;
    if (perm.size() == 0) {
      perm.resize(m);
      iota(perm.begin(), perm.end(), 1);
    }
    int sz = A.size();
    while(sz < n) {
      if (sz % m == 0) {
        rnd.shuffle(perm.begin(), perm.end());
      }
      A.push_back(perm[(sz++) % perm.size()]);
    }
  }

  vector<int> firstKNumbers(int k) {
    vector<int> nums;
    nums.resize(k);
    iota(nums.begin(), nums.end(), 1);
    return nums;
  }
};
