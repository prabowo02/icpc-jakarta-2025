#include <bits/stdc++.h>
#include <tcframe/spec.hpp>
using namespace std;
using namespace tcframe;

const int MAXN = 5000;

class ProblemSpec : public BaseProblemSpec {
protected:
    string S;

    int res;

public:
    void InputFormat() {
        LINE(S);
    }

    void OutputFormat() {
        LINE(res);
    }

    void Constraints() {
        CONS(between(S.size(), 1, MAXN));
        CONS(isUpperCase(S));
    }

    void Subtask1() {}
private:
    bool between(int x, int l, int r) {
        return l <= x && x <= r;
    }
    bool isUpperCase(string &s) {
      for (auto &c: s) {
        if (!between(c, 'A', 'Z')) return false;
      }
      return true;
    }
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
public:
    void SampleTestCase1() {
        Subtasks({1});
        Input({
            "ICPCJAKARTA",
        });
        Output({
            "9"
        });
    }

    void SampleTestCase2() {
        Subtasks({1});
        Input({
            "NGENG",
        });
        Output({
            "5"
        });
    }

    void SampleTestCase3() {
        Subtasks({1});
        Input({
            "YYY",
        });
        Output({
            "3"
        });
    }

    void SampleTestCase4() {
        Subtasks({1});
        Input({
            "DANGAN",
        });
        Output({
            "6"
        });
    }

    void SampleTestCase5() {
        Subtasks({1});
        Input({
            "AEIOUY",
        });
        Output({
            "0"
        });
    }

    void BeforeTestCase() {
        S = "";
    }

    void AfterTestCase() {
        rnd.shuffle(S.begin(), S.end());
    }

    void gen(string s, int mult = 1, string add = "") {
        string r = add;
        for (int i = 0; i < mult; i++) {
            r += s;
        }
        for (char c : r) {
            switch (c) {
                case 'A':
                    S += "AEIOU"[rnd.nextInt(5)];
                    break;
                case 'B':
                    S += "BCDFHJKLMPQRSTVWXZ"[rnd.nextInt(18)];
                    break;
                case 'Y':
                    S += 'Y';
                    break;
                case 'N':
                    S += 'N';
                    break;
                case 'G':
                    S += 'G';
                    break;
            }
        }
    }

    void TestGroup1() {
        Subtasks({1});
        CASE(S = "E");
        CASE(S = "XZ");
        CASE(S = "NAGA");
        CASE(S = "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        CASE(gen("A", MAXN));
        CASE(gen("B", MAXN));
        CASE(gen("N", MAXN));
        CASE(gen("G", MAXN));
        CASE(gen("NG", MAXN / 2));
        CASE(gen("AB", MAXN / 2));
        CASE(gen("Y", MAXN));
        CASE(gen("BAB", 1, "BBBBBBBB"));
        CASE(gen("BAB", MAXN / 3 - 1, "BBBB"));
        CASE(gen("YAY"));
        CASE(gen("YAY", MAXN / 3));
        CASE(gen("YAY-BYB"));
        CASE(gen("YAY-BYB", (MAXN - 2) / 6, "AB"));
        CASE(gen("YYY-BYB"));
        CASE(gen("YYY-BYB", (MAXN - 2) / 6, "AB"));
        CASE(gen("NAG"));
        CASE(gen("NAG", (MAXN - 1) / 6, "A"));
        CASE(gen("NAN", 1, "A"));
        CASE(gen("GAG", 1, "Y"));
        CASE(gen("GANG", 1, "Y"));
        CASE(gen("NANG", 1, "A"));
        CASE(gen("NGANG", 1, "B"));
        CASE(gen("NGY", MAXN / 3));
        CASE(gen("NGYY", MAXN / 4));
        CASE(gen("ANGY", MAXN / 4));
        CASE(gen("BNGY", MAXN / 4));
        CASE(gen("ABNGY", MAXN / 5));
        CASE(gen("NGANG", MAXN / 5));
        CASE(gen("NGYNG", MAXN / 5));
        CASE(gen("NGYYNG", MAXN / 6));
        CASE(gen("ANGYNG", MAXN / 6));
        CASE(gen("BNGYNG", MAXN / 6));
        CASE(gen("ABNGYNG", MAXN / 7));
        CASE(gen("ABNGYYNG", MAXN / 8));
        CASE(gen("GANG-NGANG", (MAXN - 1) / 9, "G"));
        CASE(gen("NANG-NGANG", (MAXN - 1) / 9, "N"));
        CASE(gen("NYN-NYG-GYG-YAY-YYY", MAXN / 15));
        CASE(gen("BAB-BAY-BYB-BYY-YYY", (MAXN - 2) / 15, "AA"));
        CASE(gen("GAG-GYG-NAN-NYN-NANG-NYNG-GANG-GYNG-NGANG-NGYNG-YYY-BAB-BYB-BYY", MAXN / 50));
    }
};