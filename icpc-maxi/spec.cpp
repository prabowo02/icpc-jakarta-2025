#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

class ProblemSpec : public BaseProblemSpec {
 protected:
  const int MAXT = 100;
  const int MAX = 1000000000;

  int T;

  int M, D;
  int ans;

  void MultipleTestCasesConfig() {
    Counter(T);
  }

  void MultipleTestCasesConstraints() {
    CONS(valueOf(T).isBetween(1, MAXT));
  }

  void InputFormat() {
    LINE(M, D);
  }

  void OutputFormat() {
    LINE(ans);
  }

  void GradingConfig() {
    TimeLimit(1);
    MemoryLimit(512);
  }

  void Constraints() {
    CONS(valueOf(M).isBetween(1, MAX));
    CONS(valueOf(D).isBetween(1, MAX));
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
        "2 4",
    });
    Output({
        "12",
    });
  }
  void SampleTestCase2() {
    Subtasks({1});
    Input({
        "165 1",
    });
    Output({
        "2",
    });
  }
  void SampleTestCase3() {
    Subtasks({1});
    Input({
        "20 20",
    });
    Output({
        "891869870",
    });
  }

  void TestGroup1() {
    Subtasks({1});

    CASE(M = 1; D = 1);
    CASE(M = 1; D = MAX);
    CASE(M = MAX; D = 1);
    CASE(M = MAX; D = MAX);

    CASE(M = MAX; D = rnd.nextInt(1, MAX));
    CASE(M = 1; D = rnd.nextInt(1, MAX));
    CASE(M = rnd.nextInt(1, MAX); D = MAX);
    CASE(M = rnd.nextInt(1, MAX); D = 1);

    CASE(M = MAX; D = (1 << 29));
    CASE(M = MAX; D = (1 << 29) - 1);

    for (int i = 10; i < 100; ++i) {
      CASE(M = rnd.nextInt(1, MAX); D = rnd.nextInt(1, MAX));
    }
  }
};
