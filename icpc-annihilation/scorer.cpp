#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ifstream inp;
ifstream out;
ifstream con;

void ac(std::string reason="") {
    std::cout << "AC\n";
    if (reason != "") {
        std::cout << reason << '\n';
    }
    exit(0);
}

void wa(std::string reason="") {
    std::cout << "WA\n";
    if (reason != "") {
        std::cout << reason << '\n';
    }
    exit(0);
}

void ok(double points, std::string reason="") {
    std::cout << "OK\n";
    std::cout << points;
    if (reason != "") {
        std::cout << " " << reason << '\n';
    }
    exit(0);
}

void registerScorer(int argc, char* argv[]) {
    if (argc != 4) {
        std::cout << "Must be run with arguments [input-file] [output-file] [contestant-output]\n";
        exit(0);
    }

    inp = std::ifstream(argv[1]);
    out = std::ifstream(argv[2]);
    con = std::ifstream(argv[3]);
}

template<class T> inline void readStream(std::ifstream &ifs, T &t) { if (!(ifs >> t)) wa(); }

void eof() {
    std::string dummy;
    if (con >> dummy) wa();
}

int N;
vector<long long> A;

vector<pair<long long, long long>> jury_ans, con_ans;

void getInput() {
    readStream(inp, N);
    A.resize(N);
    for (auto &i : A) readStream(inp, i);

    int jury_sz, con_sz;

    {
        // read JURY output
        readStream(out, jury_sz);

        jury_ans.resize(jury_sz);
        for (auto &[m, k] : jury_ans) {
            readStream(out, m);
            readStream(out, k);
        }
    }

    {
        // read CONTESTANT output
        readStream(con, con_sz);
        if (con_sz != jury_sz) wa();

        con_ans.resize(con_sz);
        for (auto &[m, k] : con_ans) {
            readStream(con, m);
            readStream(con, k);
        }

        eof();
    }
}

bool isValid(vector<long long> a, const vector<pair<long long, long long>> &operations) {
    for (const auto &[m, k] : operations) {
        if (k <= 0 || m <= k || m > 1000000000) return false;
        for (auto &x : a) {
            x = (x * k) % m;
        }
    }
    return count(a.begin(), a.end(), 0) == a.size();
}

void check() {
    if (!isValid(A, con_ans)) wa();
    ac();
}

int main(int argc, char* argv[]) {
    registerScorer(argc, argv);
    getInput();
    check();
}
