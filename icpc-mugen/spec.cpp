#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

class ProblemSpec : public BaseProblemSpec {
protected:
    // Input variables
    string T;
    int K;
    vector<string> S;

    // Output variable
    int answer;

    // Constants
    const int MIN_T_LEN   = 1;
    const int MAX_T_LEN   = 5'000;
    const int MIN_K       = 1;
    const int MAX_K       = 5'000;
    const int MIN_SI_LEN  = 1;
    const int MAX_SI_LEN  = 5'000;
    const int MAX_LEN_SUM = 1'000'000;
    const int ALPH_SIZE   = 26;

    const int SQRT_T_LEN   = static_cast<int>(sqrt(MAX_T_LEN));
    const int SQRT_LEN_SUM = static_cast<int>(sqrt(MAX_LEN_SUM));

    void InputFormat() {
        LINE(T);
        LINE(K);
        LINES(S) % SIZE(K);
    }

    void OutputFormat() {
        LINE(answer);
    }

    void GradingConfig() {
        TimeLimit(1);
        MemoryLimit(2048);
    }

    void Constraints() {
        CONS(valueOf(T.length()).isBetween(MIN_T_LEN, MAX_T_LEN));
        CONS(isAllLowercase(T));

        CONS(valueOf(K).isBetween(MIN_K, MAX_K));
        CONS(all_of(S.begin(), S.end(), [&](const string &si) {
            return (
                valueOf(si.length()).isBetween(MIN_SI_LEN, MAX_SI_LEN)
                && isAllLowercase(si)
            );
        }));
        CONS(getTotalLength(S) <= MAX_LEN_SUM);
    }

    void Subtask1() {
        Points(100);
    }

private:
    bool isAllLowercase(const string &s) {
        return all_of(
            s.begin(), s.end(),
            [&](char c) { return 'a' <= c && c <= 'z'; }
        );
    }

protected:
    int getTotalLength(const vector<string> &v) {
        int total = 0;
        for (const string &s : v) total += s.length();
        return total;
    }
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
    void SampleTestCase1() {
        Subtasks({1});
        Input({
            "ab",
            "2",
            "a",
            "b"
        });
        Output({
            "748683265"
        });
    }

    void SampleTestCase2() {
        Subtasks({1});
        Input({
            "ab",
            "4",
            "aaa",
            "abab",
            "baba",
            "bbb"
        });
        Output({
            "1"
        });
    }

    void BeforeTestCase() {
        S.clear();
    }

    void AfterTestCase() {
        // Set size
        K = S.size();

        // Shuffle all S[i]
        rnd.shuffle(S.begin(), S.end());

        // Remap all letters
        vector<int> perm(ALPH_SIZE);
        iota(perm.begin(), perm.end(), 0);
        rnd.shuffle(perm.begin(), perm.end());

        for (auto &c : T) c = perm[c - 'a'] + 'a';
        for (auto &s : S) {
            for (auto &c : s) c = perm[c - 'a'] + 'a';
        }
    }

    void TestGroup1() {
        Subtasks({1});

        // Min cases
        CASE({ T = "z"; S = {"a"}; });
        CASE({ T = "z"; S = {"z"}; });

        // Max case, total random (ans most likely 0)
        CASE({
            T = randomString(MAX_T_LEN, 26);
            S = generateVector<string>(
                MAX_LEN_SUM / MAX_SI_LEN,
                [&]{ return randomString(MAX_SI_LEN, 26); }
            );
        });

        // 'a' only cases (to test indexing bounds)
        CASE({
            T = string(1, 'a');
            S = vector<string>(
                MAX_LEN_SUM / MAX_SI_LEN,
                string(MAX_SI_LEN, 'a')
            );
        });
        CASE({
            T = string(SQRT_LEN_SUM, 'a');
            S = vector<string>(SQRT_LEN_SUM, string(SQRT_LEN_SUM, 'a'));
        });
        CASE({
            T = string(MAX_T_LEN, 'a');
            S = vector<string>(
                MAX_LEN_SUM / (MAX_T_LEN / 2),
                string(MAX_T_LEN / 2, 'a')
            );
        });
        CASE({
            T = string(MAX_T_LEN, 'a');
            S = vector<string>(MAX_K, string(MAX_LEN_SUM / MAX_K, 'a'));
        });

        // Many matches (short periodic string) case
        CASE(tie(T, S) = manyMatchesCase(MAX_T_LEN, MAX_K, 2));
        CASE(tie(T, S) = manyMatchesCase(MAX_T_LEN, MAX_K, 3));

        // Random case with small alphabet size
        CASE(tie(T, S) = randomSmallAlphabetCase(MAX_T_LEN, MAX_K, 2, 12));
        CASE(tie(T, S) = randomSmallAlphabetCase(MAX_T_LEN, MAX_K, 5, 5));

        // Fixed jump points case
        CASE(tie(T, S) = pointsFromStringCase(
            0.9 * MAX_T_LEN, SQRT_T_LEN, 0.01
        ));
        CASE(tie(T, S) = pointsFromStringCase(
            0.9 * MAX_T_LEN, MAX_T_LEN / 10, 0.005
        ));
        CASE(tie(T, S) = pointsFromStringCase(
            0.9 * MAX_T_LEN, 25, 0.005
        ));

        CASE(tie(T, S) = pointsFromPatternsCase(
            0.9 * MAX_T_LEN, 8, 10, 30, 0.005
        ));
        CASE(tie(T, S) = pointsFromPatternsCase(
            0.3 * MAX_T_LEN, 10, 23, 46, 0.01
        ));

        // Periodic T embedded in S[i] case
        CASE(tie(T, S) = periodicEmbeddedCase(20, 4, 13, 20));
        CASE(tie(T, S) = periodicEmbeddedCase(23, 3, 17, 125));
    }

private:
    // Generates a vector of specified size
    // by calling gen_func() to generate each element
    template<class T, class F>
    vector<T> generateVector(int length, F gen_func) {
        vector<T> ret(length);
        for (auto &i : ret) i = gen_func();
        return ret;
    }

    // Draws a random element from a vector
    template<class T>
    T drawRandom(const vector<T> &v) {
        return v[rnd.nextInt(0, static_cast<int>(v.size()) - 1)];
    }

    // Generates a random integer in [lo, hi] with bias
    // strength <  1 -> bias towards larger numbers
    // strength == 1 -> uniform
    // strength >  1 -> bias towards smaller numbers
    int biasedRandInt(int lo, int hi, double strength) {
        double u = rnd.nextDouble(0.0, 1.0);
        u = pow(u, strength);
        return clamp(lo + static_cast<int>(u * (hi - lo + 1)), lo, hi);
    }

    // Generates a random string of specified length
    // with elements from {'a', 'b', ..., 'a' + diff_chars - 1}
    string randomString(int length, int diff_chars) {
        string ret;
        for (int i = 0; i < length; i++) {
            ret.push_back('a' + rnd.nextInt(0, diff_chars - 1));
        }
        return ret;
    }

    // Generates t as a periodic string with specified period
    // to create many matches
    pair<string, vector<string>> manyMatchesCase(int max_t_len, int n_s, int period) {
        // generate t
        // get a random string of length period and keep adding it to t
        string pattern = randomString(period, ALPH_SIZE);
        int reps = max_t_len / period;
        int t_len = reps * period;

        string t = "";
        for (int i = 1; i <= reps; i++) t += pattern;

        // generate s
        vector<string> s;

        // to ensure ans > 0, make all appearing characters as a string,
        // and add random short substrings for more noise
        set<char> appear(pattern.begin(), pattern.end());
        for (auto a : appear) s.push_back(string(1, a));

        for (int i = 0; i < static_cast<int>(appear.size()); i++) {
            int l = rnd.nextInt(0, t_len - 1);
            int len = min(t_len - l, rnd.nextInt(1, period));
            s.push_back(t.substr(l, len));
        }

        int total_length = getTotalLength(s);

        // add extra strings around half the size of t
        // to make naive comparison take O(|s[i]| * |t|)
        while (static_cast<int>(s.size()) < n_s && total_length < MAX_LEN_SUM) {
            int l = rnd.nextDouble(0.2, 0.3) * t_len;
            int r = rnd.nextDouble(0.7, 0.8) * t_len;
            int len = r - l + 1;
            if (total_length + len > MAX_LEN_SUM) {
                len = MAX_LEN_SUM - total_length;
            }

            string cur_si = t.substr(l, len);
            s.push_back(cur_si);
            total_length += cur_si.length();
        }

        return {t, s};
    }

    // Generates t as a random string from a small alphabet
    // and s[i] as short random strings from that alphabet,
    // ensuring ans > 0 with a very high probability
    pair<string, vector<string>> randomSmallAlphabetCase(
        int max_t_len, int n_s, int diff_chars, int max_s_len
    ) {
        string t = randomString(max_t_len, diff_chars);
        vector<string> s;
        for (int i = 0; i < n_s; i++) {
            int len = rnd.nextInt(1, max_s_len);
            s.push_back(randomString(len, diff_chars));
        }
        return {t, s};
    }

    // Generates t as a random string,
    // then picks a number of "important points" in t
    // and generates s[i] as random (likely short) substrings of t
    // starting and ending at a point
    // (also add the substrings between all consecutive points
    // to ensure ans > 0)
    pair<string, vector<string>> pointsFromStringCase(
        int t_len, int n_points, double abnormal_proba
    ) {
        // Generate t
        string t = randomString(t_len, ALPH_SIZE);

        // Generate n_points - 1 random points (last point must be at t_len)
        vector<int> points(t_len - 1);
        iota(points.begin(), points.end(), 1);
        rnd.shuffle(points.begin(), points.end());
        points.resize(n_points - 1);

        points.push_back(0);      // as sentinel
        points.push_back(t_len);

        sort(points.begin(), points.end());

        // Generate s
        vector<string> s;

        // Between consecutive points
        for (int i = 1; i <= n_points; i++) {
            s.push_back(string(t.begin() + points[i-1], t.begin() + points[i]));
        }

        int total_length = t_len;

        while (static_cast<int>(s.size()) < MAX_K && total_length < MAX_LEN_SUM) {
            string cur_si;

            // abnormal? (extend outside prefix/suffix
            // or encapsulate whole t)
            if (rnd.nextDouble(0.0, 1.0) <= abnormal_proba) {
                int choice = rnd.nextInt(0, 2);

                if (choice == 0) {
                    // extend prefix
                    int pivot = biasedRandInt(1, n_points, 2.5);
                    string orig(t.begin(), t.begin() + points[pivot]);
                    int o_len = static_cast<int>(orig.length());
                    
                    // add noise to front
                    int noise_len = rnd.nextInt(1, min(MAX_SI_LEN - o_len, o_len));
                    cur_si = randomString(noise_len, ALPH_SIZE) + orig;

                } else if (choice == 1) {
                    // extend suffix
                    int pivot = biasedRandInt(0, n_points-1, 0.4);
                    string orig(t.begin() + points[pivot], t.end());
                    int o_len = static_cast<int>(orig.length());
                    
                    // add noise to back
                    int noise_len = rnd.nextInt(1, min(MAX_SI_LEN - o_len, o_len));
                    cur_si = orig + randomString(noise_len, ALPH_SIZE);

                } else {
                    // encapsulate whole t

                    // calculate how much noise to be distributed
                    // to front and back of t
                    int distrib = MAX_T_LEN - t_len - 2;
                    int cut_1 = rnd.nextInt(0, distrib);
                    int cut_2 = rnd.nextInt(0, distrib);
                    if (cut_1 > cut_2) swap(cut_1, cut_2);
                    int left_noise_len = 1 + cut_1;
                    int right_noise_len = 1 + (cut_2 - cut_1);

                    cur_si = randomString(left_noise_len, ALPH_SIZE)
                             + t
                             + randomString(right_noise_len, ALPH_SIZE);
                }
                
            } else {
                // slight bias towards 0
                int l = biasedRandInt(1, n_points-1, 1.5);

                // bias towards closer points to l
                int r = biasedRandInt(l+1, n_points, 5);

                cur_si = string(t.begin() + points[l], t.begin() + points[r]);
            }

            int cur_len = cur_si.length();

            // cut string short if total length exceeds bound
            if (total_length + cur_len > MAX_LEN_SUM) {
                cur_len = MAX_LEN_SUM - total_length;
                cur_si.resize(cur_len);
            }

            s.push_back(cur_si);
            total_length += cur_len;
        }

        return {t, s};
    }

    // Generates a specified number of patterns,
    // then forms t randomly from the patterns
    // and generates s by sampling substrings (likely short)
    // that start and end on the points where the patterns change in t
    pair<string, vector<string>> pointsFromPatternsCase(
        int max_t_len, int n_patterns, int min_pat_len, int max_pat_len,
        double abnormal_proba
    ) {
        // Generate patterns
        vector<string> patterns;
        for (int i = 0; i < n_patterns; i++) {
            int cur_len = rnd.nextInt(min_pat_len, max_pat_len);
            patterns.push_back(randomString(cur_len, ALPH_SIZE));
        }

        // Generate t randomly from patterns
        string t = "";
        vector<int> points = {0};
        while (true) {
            string cur_pat = drawRandom(patterns);
            int new_length = static_cast<int>(t.length() + cur_pat.length());
            if (new_length > max_t_len) {
                break;
            }
            t += cur_pat;
            points.push_back(new_length);
        }
        int t_len = t.length();

        // Add all patterns to s to ensure ans > 0
        vector<string> s = patterns;
        int total_length = getTotalLength(s);
        int n_points = static_cast<int>(points.size()) - 1;
        
        while (static_cast<int>(s.size()) < MAX_K && total_length < MAX_LEN_SUM) {
            string cur_si;

            // abnormal? (extend outside prefix/suffix
            // or encapsulate whole t)
            if (rnd.nextDouble(0.0, 1.0) <= abnormal_proba) {
                int choice = rnd.nextInt(0, 2);

                if (choice == 0) {
                    // extend prefix
                    int pivot = biasedRandInt(1, n_points, 5);
                    string orig(t.begin(), t.begin() + points[pivot]);
                    int o_len = static_cast<int>(orig.length());
                    
                    // add noise to front
                    int noise_len = rnd.nextInt(1, min(MAX_SI_LEN - o_len, o_len));
                    cur_si = randomString(noise_len, ALPH_SIZE) + orig;

                } else if (choice == 1) {
                    // extend suffix
                    int pivot = biasedRandInt(0, n_points-1, 0.2);
                    string orig(t.begin() + points[pivot], t.end());
                    int o_len = static_cast<int>(orig.length());
                    
                    // add noise to back
                    int noise_len = rnd.nextInt(1, min(MAX_SI_LEN - o_len, o_len));
                    cur_si = orig + randomString(noise_len, ALPH_SIZE);

                } else {
                    // encapsulate whole t

                    // calculate how much noise to be distributed
                    // to front and back of t
                    int distrib = MAX_T_LEN - t_len - 2;
                    int cut_1 = rnd.nextInt(0, distrib);
                    int cut_2 = rnd.nextInt(0, distrib);
                    if (cut_1 > cut_2) swap(cut_1, cut_2);
                    int left_noise_len = 1 + cut_1;
                    int right_noise_len = 1 + (cut_2 - cut_1);

                    cur_si = randomString(left_noise_len, ALPH_SIZE)
                             + t
                             + randomString(right_noise_len, ALPH_SIZE);
                }
                
            } else {
                // grab a small number of patterns
                int grabbed_patterns = rnd.nextInt(1, n_patterns);
                int l = rnd.nextInt(0, n_points - grabbed_patterns);
                int r = l + grabbed_patterns;

                cur_si = string(t.begin() + points[l], t.begin() + points[r]);
            }

            int cur_len = cur_si.length();

            // cut string short if total length exceeds bound
            if (total_length + cur_len > MAX_LEN_SUM) {
                cur_len = MAX_LEN_SUM - total_length;
                cur_si.resize(cur_len);
            }

            s.push_back(cur_si);
            total_length += cur_len;
        }

        return {t, s};
    }
    
    // Generates t as a small number of repeats of a pattern
    // and generates s to have a lot of occurrences in t inside it
    // by repeating the pattern and spacing it around with noise
    pair<string, vector<string>> periodicEmbeddedCase(
        int pat_length, int t_pat_reps, int max_s_pat_reps, int max_noise_len
    ) {
        // Generate pattern
        string pattern = randomString(pat_length, ALPH_SIZE);

        // Generate t from pattern
        string t = "";
        for (int i = 0; i < t_pat_reps; i++) t += pattern;

        // Generate s
        vector<string> s;
        int total_length = 0;
        while (static_cast<int>(s.size()) < MAX_K && total_length < MAX_LEN_SUM) {
            // Take a near-maximum length
            int cur_len = rnd.nextDouble(0.9, 1.0) * MAX_SI_LEN;

            // Start with noise
            string cur_si = randomString(rnd.nextInt(1, max_noise_len), ALPH_SIZE);

            // Keep adding repeats of pattern, then noise
            while (static_cast<int>(cur_si.size()) < cur_len) {
                int cur_reps = rnd.nextInt(t_pat_reps, max_s_pat_reps);
                for (int i = 0; i < cur_reps; i++) cur_si += pattern;

                cur_si += randomString(rnd.nextInt(1, max_noise_len), ALPH_SIZE);
            }

            // Cut string short if needed
            cur_si.resize(cur_len);
            if (total_length + cur_len > MAX_LEN_SUM) {
                cur_len = MAX_LEN_SUM - total_length;
                cur_si.resize(cur_len);
            }

            s.push_back(cur_si);
            total_length += cur_len;
        }

        return {t, s};
    }
};
