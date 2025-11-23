#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

class ProblemSpec : public BaseProblemSpec {
protected:
    // Input variables
    int N, M, Q;
    vector<int> X, Y;

    // Temporary variables
    vector<pair<int, int>> queries;

    // Output variable
    int answer;

    // Constants
    const int MOD   = 998'244'353;
    const int MIN_Q = 1;
    const int MAX_Q = 100'000;

    const int SQRT_MOD = static_cast<int>(sqrt(MOD));

    void InputFormat() {
        LINE(N, M, Q);
        LINES(X, Y) % SIZE(Q);
    }

    void OutputFormat() {
        LINE(answer);
    }

    void GradingConfig() {
        TimeLimit(1);
        MemoryLimit(2048);
    }

    void Constraints() {
        CONS(valueOf(N).isBetween(1, MOD - 1));
        CONS(valueOf(M).isBetween(1, MOD - 1));
        CONS(valueOf(Q).isBetween(MIN_Q, MAX_Q));
        CONS(eachElementOf(X).isBetween(1, N));
        CONS(elementsOf(X).areUnique());
        CONS(eachElementOf(Y).isBetween(0, M - 1));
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
            "1 0",
            "2 1"
        });
        Output({
            "1"
        });
    }

    void SampleTestCase2() {
        Subtasks({1});
        Input({
            "100000 100000 1",
            "100000 0"
        });
        Output({
            "373304036"
        });
    }

    void BeforeTestCase() {
        X.clear();
        Y.clear();
    }

    void AfterTestCase() {
        // Set size
        Q = queries.size();

        // Shuffle query pairs
        rnd.shuffle(queries.begin(), queries.end());

        // Separate into X and Y
        for (auto [x, y] : queries) {
            X.push_back(x);
            Y.push_back(y);
        }
    }

    void TestGroup1() {
        Subtasks({1});

        // Min/max cases
        CASE({
            N = 1; M = 1;
            queries = {{1, 0}};
        });
        CASE({
            N = MAX_Q; M = 1;
            queries = coverIndices(N, M);
        });
        CASE({
            N = MOD - 1; M = 1;
            queries = {{23, 0}};
        });
        CASE({
            N = MOD - 1; M = MOD - 1;
            queries = randomQueries(N, M, MAX_Q);
        });
        CASE({
            N = MOD - 1; M = MOD - 1;
            queries = randomQueries(N, M, 1);
        });

        // Random cases
        CASE({
            N = rnd.nextInt(23*MAX_Q, 46*MAX_Q);
            M = rnd.nextInt(0.5*MOD, MOD - 1);
            queries = randomQueries(N, M, MAX_Q);
        });
        CASE({
            N = MOD - 377;
            M = rnd.nextInt(1, MOD);
            queries = randomQueries(N, M, MAX_Q);
        });
        CASE({
            N = 377'358'491;
            M = 323;
            queries = randomQueries(N, M, MAX_Q - 377);
        });
        
        // Almost all indices covered
        CASE({
            N = 2*MAX_Q + 23;
            M = rnd.nextInt(0.5*SQRT_MOD, SQRT_MOD);
            queries = randomQueries(N, M, MAX_Q);
        });

        // Cover all divisors of a number, then add random queries
        CASE({
            N = 735'134'400;
            M = rnd.nextInt(0.9*MOD, MOD - 7);
            queries = coverDivisors(N, M, MAX_Q);
        });
        CASE({
            N = 698'377'680;
            M = rnd.nextInt(0.7*MOD, 0.8*MOD);
            queries = coverDivisors(N, M, MAX_Q);
        });

        // All Y are equal
        CASE({
            N = MOD - 13;
            M = MOD - 13;
            queries = allYEqualQueries(N, MAX_Q, 0);
        });
        CASE({
            N = rnd.nextInt(0.9*MOD, MOD - 1);
            M = rnd.nextInt(0.9*MOD, MOD - 1);
            queries = allYEqualQueries(N, MAX_Q, M - 1);
        });
        CASE({
            N = rnd.nextInt(0.9*MOD, MOD - 1);
            M = rnd.nextInt(0.9*MOD, MOD - 1);
            queries = allYEqualQueries(N, MAX_Q, rnd.nextInt(0, M - 1));
        });
    }

private:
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

    // Cover all indices [1, n] with queries
    vector<pair<int, int>> coverIndices(int n, int m) {
        vector<pair<int, int>> que;
        for (int i = 1; i <= n; i++) {
            que.push_back({i, rnd.nextInt(0, m-1)});
        }
        return que;
    }

    // Total random queries
    vector<pair<int, int>> randomQueries(int n, int m, int q) {
        vector<int> xs = randomDistinctVector(q, 1, n);
        vector<int> ys = randomVector(q, 0, m-1);

        vector<pair<int, int>> que;
        for (int i = 0; i < q; i++) {
            que.push_back({xs[i], ys[i]});
        }
        return que;
    }

    // Cover all divisors of n with queries,
    // then add more queries if there is more space
    vector<pair<int, int>> coverDivisors(int n, int m, int q) {
        set<int> x_vals;
        for (int i = 1; i*i <= n; i++) {
            if ((n % i) == 0) {
                x_vals.insert(i);
                x_vals.insert(n / i);
            }
        }
        while (static_cast<int>(x_vals.size()) < q) {
            x_vals.insert(rnd.nextInt(1, n));
        }
        vector<int> xs(x_vals.begin(), x_vals.end());
        xs.resize(q); // cut if too many
        
        vector<int> ys = randomVector(q, 0, m - 1);
        
        vector<pair<int, int>> queries;
        for (int i = 0; i < q; i++) {
            queries.push_back({xs[i], ys[i]});
        }
        return queries;
    }

    // Make queries with all y values equal
    vector<pair<int, int>> allYEqualQueries(int n, int q, int y_val) {
        vector<int> xs = randomDistinctVector(q, 1, n);
        vector<pair<int, int>> que;
        for (int i = 0; i < q; i++) {
            que.push_back({xs[i], y_val});
        }
        return que;
    }
};
