/*
    Runs random test cases and compare the results of linear and quadratic solutions.
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

int N;
char G[3][MAXN];

void randomize() {
    N = 25;
    for (int r = 0; r < 3; r++) {
        for (int i = 0; i < N; i++) {
            G[r][i] = rand() % 100 < 95 ? '.' : '#';
        }
        G[r][N] = 0;
    }
}


int main() {
    srand(time(NULL));

    for (int x = 0; x < 100000; x++) {
        randomize();

        ofstream tc("tc.in");
        tc << N << "\n";
        for (int r = 0; r < 3; r++) {
            tc << G[r] << "\n";
        }
        tc.close();

        system("./solution < tc.in > linear.out");
        system("./solution_quadratic < tc.in > quadratic.out");

        int diff = system(
            "head -n 1 linear.out > tmp1 && "
            "head -n 1 quadratic.out > tmp2 && "
            "diff -q tmp1 tmp2 > /dev/null"
        );

        if (diff) {
            cout << "Input:\n";
            system("cat tc.in");
            cout << "\n--- linear.out ---\n";
            system("cat linear.out");
            cout << "\n--- quadratic.out ---\n";
            system("cat quadratic.out");
            break;
        }
    }
}
