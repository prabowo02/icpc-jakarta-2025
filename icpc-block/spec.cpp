#include <bits/stdc++.h>
#include <tcframe/spec.hpp>
using namespace tcframe;

class ProblemSpec : public BaseProblemSpec {
protected:
    const int MIN_N = 1;
    const int MAX_N = 200'000;
    const int MIN_Wi = 0;
    const int MAX_Wi = 1'000'000'000;


    int N;
    vector<int> W;
    int res;

    void InputFormat() {
        LINE(N);
        LINE(W % SIZE(N));
    }

    void OutputFormat() {
        LINE(res);
    }

    void GradingConfig() {
        TimeLimit(1);
        MemoryLimit(64);
    }

    void Constraints() {
        CONS(MIN_N <= N && N <= MAX_N);
        CONS(eachElementBetween(W, MIN_Wi, MAX_Wi));
    }

    void Subtask1() {
        Points(100);
    }

private:
    bool eachElementBetween(const vector<int>& v, int minValue, int maxValue) {
        for (int x : v) {
            if (x < minValue || x > maxValue) {
                return false;
            }
        }
        return true;
    }
};


class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
    void SampleTestCase1() {
        Subtasks({1});
        Input({
            "5",
            "2 3 4 2 3"
        });
        Output({
            "3"
        });
    }

    void SampleTestCase2() {
        Subtasks({1});
        Input({
            "13",
            "2 5 6 6 4 3 4 3 1 2 4 8 4"
        });
        Output({
            "4"
        });
    }

    void SampleTestCase3() {
        Subtasks({1});
        Input({
            "3",
            "1 0 2"
        });
        Output({
            "1"
        });
    }

    void SampleTestCase4() {
        Subtasks({1});
        Input({
            "1",
            "0"
        });
        Output({
            "0"
        });
    }

    void BeforeTestCase() {
        W.clear();
    }

    void TestGroup1() {
        Subtasks({1});
        CASE(N = 10, W = {10, 9, 1, 10, 12, 11, 6, 2, 10, 8});
        CASE(N = 20, W = {1, 2, 3, 4, 5, 4, 3, 2, 1, 0, 1, 2, 3, 4, 3, 2, 1, 0, 0, 0});
        CASE(N = 3, W = {10, 0, 10});
        CASE(N = 10, W = {0, 7, 7, 0, 9, 9, 0, 0, 1000, 0});
        CASE(N = 1, W = {1000});
        CASE(N = 10, W = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
        CASE(N = 10, W = {1, 2, 3, 4, 5, 0, 7, 8, 9, 10});
        CASE(N = 10, W = {1, 2, 3, 0, 5, 6, 0, 8, 9, 10});
        CASE(N = 6, W = {4, 4, 4, 4, 4, 4});
        CASE(N = 12, W = {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4});
        CASE(N = 3, W = {9, 9, 9});
        CASE(N = 19, W = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
        CASE(N = 25, W = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1});
        CASE(N = 17, W = {1, 3, 2, 5, 4, 7, 6, 9, 8, 9, 6, 7, 4, 5, 2, 3, 1});

        CASE(N = 100; randomElements(0, MAX_Wi));
        CASE(N = MAX_N; randomElements(0, 5));
        CASE(N = MAX_N, randomElements(0, MAX_N / 7));
        CASE(N = MAX_N, randomElements(MAX_N / 7, MAX_N));
        CASE(N = MAX_N, randomElements(0, MAX_Wi));
        CASE(N = MAX_N, randomElements(MAX_Wi, MAX_Wi));
    }

private:
    void randomElements(int minValue, int maxValue) {
        for (int i = 0; i < N; i++) {
            W.push_back(rnd.nextInt(minValue, maxValue));
        }
    }
};
