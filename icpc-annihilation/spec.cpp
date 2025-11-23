#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

class ProblemSpec : public BaseProblemSpec {
protected:
    // Input variables
    int N;
    vector<int> A;

    // Output variable
    int q;
    vector<int> m, k;

    // Constants
    const int MIN_N  = 1;
    const int MAX_N  = 100'000;
    const int MIN_AI = 1;
    const int MAX_AI = 1'000'000'000;

    const int SQRT_MAX_AI = static_cast<int>(sqrt(1'000'000'000));

    void InputFormat() {
        LINE(N);
        LINE(A % SIZE(N));
    }

    void OutputFormat() {
        LINE(q);
        LINES(m, k) % SIZE(q);
    }

    void GradingConfig() {
        TimeLimit(1);
        MemoryLimit(2048);
    }

    void StyleConfig() {
        CustomScorer();
    }

    void Constraints() {
        CONS(valueOf(N).isBetween(MIN_N, MAX_N));
        CONS(eachElementOf(A).isBetween(MIN_AI, MAX_AI));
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
            "5",
            "4 1 2 6 3"
        });
        Output({
            "2",
            "12 6",
            "3 2"
        });
    }

    void SampleTestCase2() {
        Subtasks({1});
        Input({
            "2",
            "9 9"
        });
        Output({
            "1",
            "3 1"
        });
    }

    void BeforeTestCase() {
        A.clear();
    }

    void AfterTestCase() {
        rnd.shuffle(A.begin(), A.end());
    }

    void TestGroup1() {
        Subtasks({1});

        // Min/max cases
        CASE({ N = 1; A = {1}; });
        CASE({ N = MAX_N; A = vector<int>(N, MAX_AI); });

        // GCD = 1
        {
            CASE({
                N = MAX_N;
                A = vector<int>(N);
                iota(A.begin(), A.end(), 1);
            });
            CASE({
                N = MAX_N;
                A = removeGCD(randomVector(N, MIN_AI, MAX_AI));
            });
            CASE({
                N = MAX_N;
                A = removeGCD(randomDistinctVector(N, 0.99*MAX_AI, MAX_AI));
            });
            CASE({
                N = MAX_N;
                A = removeGCD(randomVector(N, 0.9*MAX_AI, MAX_AI));
            });
        }

        // GCD > 1
        {
            // Random case
            CASE({
                N = MAX_N;
                A = randomMultiply(randomVector(N, MIN_AI, SQRT_MAX_AI));
            });
            CASE({
                N = MAX_N;
                A = randomMultiply(randomDistinctVector(N, MIN_AI, 23 * N));
            });

            // GCD = large primes
            CASE({
                N = MAX_N;
                A = vectorOfMultiples(N, 17'784'439);
            });
            CASE({
                N = MAX_N;
                A = vectorOfMultiples(N, 145'549);
            });
            CASE({
                N = MAX_N;
                A = vectorOfMultiples(N, 3'773'597);
            });

            // GCD highly composite number
            CASE({
                N = MAX_N;
                A = vector<int>(N, 735'134'400);
            });
            CASE({
                N = MAX_N;
                A = vectorOfMultiples(N, 110'880);
            });

            // One highly composite number as minimum
            // The rest are bigger
            CASE({
                N = MAX_N;
                A = randomVector(N - 1, 735'134'401, MAX_AI);
                A.push_back(735'134'400);
            });
            CASE({
                N = MAX_N;
                A = vectorOfMultiples(N - 1, 7'560);
                A.push_back(7'560);
            });
        }
        
        // Originally GCD > 1, but something is inserted to make GCD = 1
        {
            CASE({
                N = MAX_N;
                A = vectorOfMultiples(N - 1, 15'120);
                A.push_back(randomCoprimeTo(vectorGCD(A)));
            });
            CASE({
                N = MAX_N;
                A = randomMultiply(
                    randomDistinctVector(N - 1, MIN_AI, 23.23 * N)
                );
                A.push_back(randomCoprimeTo(vectorGCD(A)));
            });
        }
    }

private:
    // Returns the GCD of a vector
    int vectorGCD(const vector<int> &v) {
        int g = 0;
        for (auto i : v) g = gcd(g, i);
        return g;
    }

    // Divides the vector by its GCD
    vector<int> removeGCD(vector<int> v) {
        int g = vectorGCD(v);
        for (auto &i : v) i /= g;
        return v;
    }

    // Generates a random vector with n elements in [lo, hi]
    vector<int> randomVector(int n, int lo, int hi) {
        vector<int> v(n);
        for (auto &i : v) i = rnd.nextInt(lo, hi);
        return v;
    }

    // Generates a ranndom vector with n *distinct* elements in [lo, hi]
    vector<int> randomDistinctVector(int n, int lo, int hi) {
        set<int> s;
        while (static_cast<int>(s.size()) < n) {
            s.insert(rnd.nextInt(lo, hi));
        }
        return vector(s.begin(), s.end());
    }

    // Multiplies a vector by a random number such that its elements
    // still fit under the constraints
    vector<int> randomMultiply(vector<int> v) {
        int max_mult = MAX_AI / *max_element(v.begin(), v.end());
        int mult = rnd.nextInt(1, max_mult);
        for (auto &i : v) i *= mult;
        return v;
    }

    // Generates a vector whose elements are all multiples of val
    vector<int> vectorOfMultiples(int n, int val) {
        int bound = MAX_AI / val;
        vector<int> v = randomVector(n, 1, bound);
        for (auto &i : v) i *= val;
        return v;
    }

    // Generates a random number coprime to x
    int randomCoprimeTo(int x) {
        while (true) {
            int y = rnd.nextInt(MIN_AI, MAX_AI);
            if (gcd(x, y) == 1) return y;
        }
    }
};
