#include <tcframe/spec.hpp>
#include <bits/stdc++.h>
using namespace tcframe;

const int kMaxN = 300;

class ProblemSpec : public BaseProblemSpec {
protected:
    int N;
    vector<int> A;
    int ANS;

    void InputFormat() {
        LINE(N);
        LINE(A % SIZE(N));
    }

    void OutputFormat() {
        LINE(ANS);
    }

    void GradingConfig() {
        TimeLimit(1);
        MemoryLimit(256);
    }

    void Constraints() {
        CONS(2 <= N && N <= kMaxN);
        CONS(A[0] == 1);
        CONS(eachElementBetween<int>(A, 1, N));
        CONS(eachElementUnique<int>(A));
    }

    void Subtask1() {
        Points(100);
    }

    template<class T>
    bool eachElementBetween(vector<T> v, T lo, T hi) {
        return all_of(v.begin(), v.end(), [&](T x) {
            return lo <= x && x <= hi;
        });
    }

    template<class T>
    bool eachElementUnique(vector<T> v) {
        set<T> uniq(v.begin(), v.end());
        return uniq.size() == v.size();
    }
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
    void SampleTestCase1() {
        Subtasks({1});

        Input({
            "4",
            "1 3 4 2",
        });
        Output({
            "3"
        });
    }

    void SampleTestCase2() {
        Subtasks({1});

        Input({
            "10",
            "1 2 3 4 5 6 7 8 9 10",
        });
        Output({
            "515546413"
        });
    }

    void BeforeTestCase() {
        A.clear();
    }

    void AfterTestCase() {
        for (int i = 0 ; i < A.size() ; i++) {
            A[i]++;
        }
        A.insert(A.begin(), 1);
        N = A.size();
    }

    void TestGroup1() {
        Subtasks({1});

        generateGeneralCases(kMaxN);
    }

private:
    void generateGeneralCases(int maxN) {
        // min case
        CASE(
            A = {1}
        );
        
        // max cases
        CASE(
            increasingPermutation(maxN-1)
        );
        CASE(
            decreasingPermutation(maxN-1)
        );
        CASE(
            zigZagPermutation(maxN-1)
        );
        
        // near max cases
        CASE(
            increasingPermutation(rnd.nextInt(9*maxN/10, maxN-1))
        );
        CASE(
            decreasingPermutation(rnd.nextInt(9*maxN/10, maxN-1))
        );
        CASE(
            zigZagPermutation(rnd.nextInt(9*maxN/10, maxN-1))
        );

        // near max cases, with some small distortions
        CASE(
            increasingPermutation(rnd.nextInt(9*maxN/10, maxN-1)),
            randomSwap(rnd.nextInt(1, 20))
        );
        CASE(
            decreasingPermutation(rnd.nextInt(9*maxN/10, maxN-1)),
            randomSwap(rnd.nextInt(1, 20))
        );
        CASE(
            zigZagPermutation(rnd.nextInt(9*maxN/10, maxN-1)),
            randomSwap(rnd.nextInt(1, 20))
        );

        // randoms
        CASE(
            randomPermutation(rnd.nextInt(9*maxN/10, maxN-1))
        );
        CASE(
            randomPermutation(rnd.nextInt(2, maxN-1))
        );
    }

    void increasingPermutation(int n) {
        A.resize(n);
        iota(A.begin(), A.end(), 1);
    }

    void decreasingPermutation(int n) {
        increasingPermutation(n);
        std::reverse(A.begin(), A.end());
    }

    void zigZagPermutation(int n) {
        for (int l = 1, r = n, mode = rnd.nextInt(2) ; l <= r ; mode = mode ^ 1) {
            if (mode == 0) {
                A.push_back(l); l++;
            } else {
                A.push_back(r); r--;
            }
        }
    }

    void randomPermutation(int n) {
        increasingPermutation(n);
        rnd.shuffle(A.begin(), A.end());
    }

    void randomSwap(int swapCount) {
        for (int i = 0 ; i < swapCount ; i++) {
            int u = rnd.nextInt(A.size());
            int v = rnd.nextInt(A.size());
            std::swap(A[u], A[v]);
        }
    }
};
