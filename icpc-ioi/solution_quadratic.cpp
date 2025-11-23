/*
    The difference between this quadratic solution and the linear one,
    is that for each i, we brute-force all possible indices as MATCH(i).

    Given the index MATCH(i), we want to know the longest "I" we can make
    to the left of it.

    This can be computed using an auxillary "prefix max" array.
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;

int N;
char G[3][MAXN];

bool is_free[MAXN], is_hollow[MAXN];

struct match {
    int half_o_left_pos;
    int i_right_pos;
    int i_length;
    int score;

    bool operator<(const match& o) const {
        return score < o.score;
    }
};

int score(int half_o_length, int i_length) {
    return 2*half_o_length+1 + 3*i_length;
}

int max_i_length_ending_at[MAXN];
int max_i_length_ending_at_most_at[MAXN];
int i_right_pos_for_max_i_length_ending_at_most_at[MAXN];

void solve_half(match ans[]) {
    for (int i = 1; i <= N; i++) {
        if (is_free[i]) {
            max_i_length_ending_at[i] = max_i_length_ending_at[i-1] + 1;
        } else {
            max_i_length_ending_at[i] = 0;
        }
        max_i_length_ending_at_most_at[i] = max_i_length_ending_at_most_at[i-1];
        i_right_pos_for_max_i_length_ending_at_most_at[i] = i_right_pos_for_max_i_length_ending_at_most_at[i-1];

        if (max_i_length_ending_at_most_at[i] < max_i_length_ending_at[i]) {
            max_i_length_ending_at_most_at[i] = max_i_length_ending_at[i];
            i_right_pos_for_max_i_length_ending_at_most_at[i] = i;
        }


        for (int j = i; j >= 3; j--) {
            if (is_free[j]) {
                int half_o_length = i-j+1;
                int i_length = min(half_o_length, max_i_length_ending_at_most_at[j-2]);
                if (i_length) {
                    match m;
                    m.half_o_left_pos = j;
                    m.i_length = i_length;
                    m.i_right_pos = i_right_pos_for_max_i_length_ending_at_most_at[j-2];
                    m.score = score(half_o_length, i_length);

                    ans[i] = max(ans[i], m);
                }
            } else if (!is_hollow[j]) {
                break;
            }
        }
    }
}

match ans_prefix[MAXN], ans_suffix[MAXN];

pair<int, int> solve() {
    for (int i = 0; i <= N; i++) {
        ans_prefix[i] = ans_suffix[i] = {};
    }

    solve_half(ans_prefix);
    for (int i = 1; i <= N/2; i++) {
        swap(is_free[i], is_free[N-i+1]);
        swap(is_hollow[i], is_hollow[N-i+1]);
    }

    solve_half(ans_suffix);
    for (int i = 1; i <= N/2; i++) {
        swap(is_free[i], is_free[N-i+1]);
        swap(is_hollow[i], is_hollow[N-i+1]);
    }

    int res = 0, split_at = 0;
    for (int i = 1; i < N; i++) {
        if (ans_prefix[i].score && ans_suffix[N-i].score) {
            if (res < ans_prefix[i].score + ans_suffix[N-i].score) {
                res = ans_prefix[i].score + ans_suffix[N-i].score;
                split_at = i;
            }
        }
    }
    return make_pair(res, split_at);
}

char R[3][MAXN];

void print_solution(int split_at) {
    for (int r = 0; r < 3; r++) {
        for (int i = 1; i <= N; i++) {
            R[r][i] = G[r][i];
        }
    }

    match m = ans_prefix[split_at];
    for (int i = split_at; i >= m.half_o_left_pos; i--) {
        R[0][i] = R[2][i] = 'O';
    }
    R[1][m.half_o_left_pos] = 'O';
    for (int i = m.i_right_pos, k = 0; k < m.i_length; k++, i--) {
        R[0][i] = R[1][i] = R[2][i] = 'I';
    }

    m = ans_suffix[N-split_at];
    for (int i = N-split_at; i >= m.half_o_left_pos; i--) {
        int ii = N-i+1;
        R[0][ii] = R[2][ii] = 'O';
    }
    R[1][N-m.half_o_left_pos+1] = 'O';
    for (int i = m.i_right_pos, k = 0; k < m.i_length; k++, i--) {
        int ii = N-i+1;
        R[0][ii] = R[1][ii] = R[2][ii] = 'I';
    }

    for (int r = 0; r < 3; r++) {
        for (int i = 1; i <= N; i++) {
            printf("%c", R[r][i]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    scanf("%d", &N);
    for (int r = 0; r < 3; r++) {
        scanf("%s", G[r] + 1);
    }

    for (int i = 1; i <= N; i++) {
        is_free[i] = (G[0][i] == '.') && (G[1][i] == '.') && (G[2][i] == '.');
        is_hollow[i] = (G[0][i] == '.') && (G[2][i] == '.');
    }

    int res, split_at;
    tie(res, split_at) = solve();

    // The "O" must be at least 3 columns wide.
    if (res <= 2 * score(1, 1)) {
        printf("-1\n");
        return 0;
    }

    printf("%d\n", res);
    // print_solution(split_at);
}
