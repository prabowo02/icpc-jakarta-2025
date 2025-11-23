#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

const int MAXN = 5;
const int MAXM = 100000;
const int MAXQ = 100000;
const int MAXA = 100000;
const int MAXW = 10000;

class ProblemSpec : public BaseProblemSpec {
 protected:

  int N, M, Q;
  vector<vector<int>> A;
  vector<int> X, Y, W;

  vector<long long> ans;

  void InputFormat() {
    LINE(N, M, Q);
    GRID(A) % SIZE(N, M);
    LINES(X, Y, W) % SIZE(Q);
  }

  void OutputFormat() {
    LINES(ans) % SIZE(Q);
  }

  void GradingConfig() {
    TimeLimit(2);
    MemoryLimit(512);
  }

  void Constraints() {
    CONS(valueOf(N).isBetween(1, MAXN));
    CONS(valueOf(M).isBetween(1, MAXM));
    CONS(valueOf(Q).isBetween(1, MAXQ));
    CONS(eachElementOf(A).isBetween(0, MAXA));

    CONS(eachElementOf(X).isBetween(1, N));
    CONS(eachElementOf(Y).isBetween(1, M));
    CONS(eachElementOf(W).isBetween(1, MAXW));
  }

  void Subtask1() {
    Points(100);
  }
};


class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
  void SampleTestCase1() {
    Subtasks({1});
    Input({
        "2 3 2",
        "0 2 1",
        "0 1 1",
        "1 2 1",
        "2 3 5",
    });
    Output({
        "5",
        "5",
    });
  }

  void BeforeTestCase() {
    A.clear();
    X.clear(); Y.clear(); W.clear();
  }

  void TestGroup1() {
    Subtasks({1});

    CASE(N = MAXN; M = MAXM; Q = MAXQ; A = randomA(N, M); addRandomQueries(Q));
    CASE(N = 1; M = 1; Q = MAXQ; A = randomA(N, M); addRandomQueries(Q));
    CASE(N = MAXN; M = 1; Q = MAXQ; A = randomA(N, M); addRandomQueries(Q));
    CASE(N = 1; M = MAXM; Q = MAXQ; A = randomA(N, M); addRandomQueries(Q));

    CASE(N = 1; M = 1; Q = MAXQ; A = {{MAXA}}; X = Y = vector<int>(Q, 1);W = vector<int>(Q, MAXW));
    CASE(N = MAXN; M = MAXM; Q = MAXQ; A = randomA(N, M, MAXA, MAXA); X = Y = vector<int>(Q, 1);W = vector<int>(Q, MAXW));
    CASE(N = MAXN; M = MAXM; Q = MAXQ; A = randomA(N, M, 0, 0); X = Y = vector<int>(Q, 1);W = vector<int>(Q, MAXW));
    CASE(N = MAXN; M = MAXM; Q = MAXQ; A = randomA(N, M, 0, 0); X = Y = vector<int>(Q, 1);W = vector<int>(Q, 1));
    
    CASE(N = MAXN; M = MAXM; Q = MAXQ; A = randomA(N, M, MAXA, MAXA); addRandomQueries(Q));
    CASE(N = MAXN; M = MAXM; Q = MAXQ; A = randomA(N, M, 0, 0); addRandomQueries(Q));
    CASE(N = MAXN; M = 1 << N; Q = MAXQ; A = randomA(N, M); addRandomQueries(Q));
    CASE(N = MAXN; M = 1 << N; Q = MAXQ; A = randomA(N, M); addRandomQueries(Q));
  }

  vector<vector<int>> randomA(int N, int M, int lo=0, int hi=MAXA) {
    vector<vector<int>> ret(N, vector<int>(M));
    for (int i = 0; i < N; ++i) {
      for (int j = 0; j < M; ++j) {
        ret[i][j] = rnd.nextInt(lo, hi);
      }
    }
    return ret;
  }

  void addRandomQuery() {
    X.push_back(rnd.nextInt(1, N));
    Y.push_back(rnd.nextInt(1, M));
    W.push_back(rnd.nextInt(1, MAXW)); 
  }

  void addRandomQueries(int Q) {
    for (int i = 0; i < Q; ++i) {
      addRandomQuery();
    }
  }
};
