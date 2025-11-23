/*
    General Idea

    Any solution can be split into left and right parts:

               |
    .III..OOOO | OO.II.
    .III..O... | .O.II.
    .III..OOOO | OO.II.
               |

    , where each part contains a "half-O" and an "I", and the length of "half-O" is at least the length of "I".

    Let's consider the left part. (The right part can be solved similarly, by reversing the input.)

    We iterate the columns from the left to right.
    For each column i, we fix this is as the rightmost "half-O" (if possible).
    Then, we try to match it with a previous column to be the leftmost "half-O" (if any).

    Let MATCH(i) be the position of the leftmost "half-O", which gives the max score,
    given that column i is the rightmost "half-O".

    .III..OOOOO
    .III..O....
    .III..OOOOO
          |   |
          |   +-- i
          |
          +-- MATCH(i)

    We will show that for each i, there is only a constant number of possible MATCH(i) to check.
    Therefore, the solution works in O(N).
*/


#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

int N;
char G[3][MAXN];

/*
    Properties of a column.
   
    free            hollow
     .               .
     .               ? (. / #)
     .               .
*/
bool is_free[MAXN], is_hollow[MAXN];

/*
    For each column i, when looking for the best MATCH(i), there are several candidates.
    To choose the best candidate, we will maintain a list of "wings" based on the
    processed columns so far.

    A wing consists of:
    - A "block": maximal contiguous free columns.
    - An "anchor" (optional): the first free column that is "connected" to the current position,
      after the first non-free column after the block.

    A column is connected to another column, if all columns between them are hollow (or free).
    The entire wing is considered connected if all columns in its block are connected to the current column.

    For example, there are 4 wings in the below illustration:

                         +-- current column
                         |
        #...##............
        #...###.#.....#...
        #...###...........
    w1:  bbb~~~a             (not connected)
    w2:        b~a           (connected)
    w3:          bbbbb~a     (connected)
    w4:                bbb   (connected, no anchor)

    (b = block, a = anchor)
*/
struct wing {
    int left_pos;
    int block_length;
    int anchor_pos;
    bool is_connected;
};

// We want to match each column with a wing, to produce a "half-O" and "I" with the maximum score (half-score).
struct match {
    int half_o_left_pos;
    int i_right_pos;
    int i_length;
    int score;

    bool operator<(const match& o) const {
        return score < o.score;
    }
};

// The score of a half-part.
int score(int half_o_length, int i_length) {
    return (2 * half_o_length + 1) + (3 * i_length);
}

// Given the right position of a half-O (the current column), match it with the wing (if possible).
match match_wing(wing w, int half_o_right_pos) {
    match res = {};

    // This wing is non-existent (e.g. sentinel).
    if (!w.block_length) {
        return res;
    }

    if (w.anchor_pos) {
        /*
            "I" in block, leftmost "half-O" in anchor.

                          +-- half_o_right_pos
                          |
                          |           +-- i_length
                          |           |
                          |          vvv
            #...##.........         #III##.OOOOOOOO
            #...###.#......    ->   #III###O#......
            #...###........         #III###OOOOOOOO
             bbb~~~a                   |   |
                                       |   +-- half_o_left_pos
                                       |
                                       +-- i_right_pos
        */

        int half_o_length = half_o_right_pos - w.anchor_pos + 1;
        int i_length = min(w.block_length, half_o_length);

        match m;
        m.half_o_left_pos = w.anchor_pos;
        m.i_right_pos = w.left_pos + w.block_length - 1;
        m.i_length = i_length;
        m.score = score(half_o_length, i_length);
        res = max(res, m);
    }

    if (w.is_connected && w.block_length > 2) {
        /*
            "I" and leftmost "half-O" in block.

                          +-- half_o_right_pos
                          |
                          |           +-- i_length
                          |           |
                          |          vv
            #..............         #II.OOOOOOOOOOO
            #....##.#......    ->   #II.O##.#......
            #..............         #II.OOOOOOOOOOO
             bbbb~~a                  | |
                                      | +-- half_o_left_pos
                                      |
                                      +-- i_right_pos


                          +-- half_o_right_pos
                          |
                          |                   +-- i_length
                          |                   |
                          |                  vv
            #..............         #........II.OOO 
            #....##.#......    ->   #....##.#II.O..
            #..............         #........II.OOO
                     bbbbbb                   | |
                                              | +-- half_o_left_pos
                                              |
                                              +-- i_right_pos
        */

        int total_length = half_o_right_pos - w.left_pos + 1;
        int i_length = min(w.block_length - 2, (total_length - 1) / 2);
        int half_o_length = total_length - i_length - 1;

        match m;
        m.half_o_left_pos = half_o_right_pos - half_o_length + 1;
        m.i_right_pos = m.half_o_left_pos - 2;
        m.i_length = i_length;
        m.score = score(half_o_length, i_length);
        res = max(res, m);
    }

    return res;
}

/*
    For each column i, consider it as the right position of a half-O (if possible),
    match it with a wing that gives the maximum score,
    then store the result in ans[i].

    THEOREM:
    We only need to maintain at most 3 wings: 2 non-"tails" (= "heads") and 1 "tail".

    A wing is a called "tail" if its rightmost block is the current column.
    In other words, its block could still be extended when we advance to the next column.
*/
void solve_half(match ans[]) {
    // heads can only contain at most 2 elements.
    // Using a deque makes it easier to push or pop either element.
    deque<wing> heads = {{}, {}};

    wing tail = {};

    // ("{}" is an empty wing; added as a sentinel to simplify the computation.)

    for (int i = 1; i <= N; i++) {
        /*
            LEMMA 1:

            Let w1 and w2 be wings, where w1.left_pos < w2.left_pos.
            If w2.block_length <= w1.block_length,
                then the w2 can't be better than w1 when matched with the current column.

            In this case, we can drop w2 from the list of candidates.


            LEMMA 2:

            Let w be a wing.
            If w.left_pos + (2 * w.block_length) < i,
                then if w is not the best candidate,
                    then w will never be the best wing when matched with the current column i.

            In this case, we can drop w2 from the list of candidates.


            LEMMA 3:
            
            Consider two wings which are not connected (is_connected = false).
            Then, the one with the longer block, will always be better than the one with the shorter block,
            when matched with the current column.

            In this case, we can just keep one disconnected wing, which is the one with the longest block.
        */


        // Loop invariants for the heads
        if (heads.front().block_length && heads.back().block_length) {
            // From Lemma 1
            assert(heads.front().block_length <= heads.back().block_length);

            // From Lemma 3
            assert(heads.back().is_connected);
        }

        if (is_free[i]) {
            if (tail.block_length) {
                // Extend the current tail.
                tail.block_length++;
            } else {
                // Create a new tail.
                tail.left_pos = i;
                tail.block_length = 1;
                tail.anchor_pos = 0;
                tail.is_connected = true;

                // The new tail could be the new anchor of the rightmost head,
                // if it does not have any yet.
                if (heads.back().anchor_pos == 0) {
                    heads.back().anchor_pos = i;
                }
            }
        } else if (is_hollow[i]) {
            /*
                There will be at most 3 wings as follows:

                                     v--- current column (hollow)
                ....    .....    .... 
                ....    .....    ...?
                ....    .....    ....
                 |        |       |
                 |        |       +-- tail
                 |        +-- heads.back()
                 +-- heads.front()
            */

            // From Lemma 1, the tail must be longer than the right head, for it to still remain a candidate.
            if (tail.block_length > heads.back().block_length) {
                // Both heads already satisfy the condition for Lemma 2,
                // because the tail has the longest block length at this point.
                //
                // So, we can keep just one of them as a candidate,
                // which is the one that gives the better score when matched with the current column.
                if (match_wing(heads.back(), i).score > match_wing(heads.front(), i).score) {
                    heads.pop_front();
                } else {
                    heads.pop_back();
                }

                // Now, the tail becomes one of the heads.
                heads.push_back(tail);

            } // (Otherwise, both heads remain candidates.)

            // No tail anymore since the current column is not a free column.
            tail = {};
        } else {
            // All wings become disconnected.
            // From Lemma 3, we can just keep one of them, as head,
            // which is the one with the longest block length.

            wing longest_wing = tail;
            if (heads.back().block_length > longest_wing.block_length) {
                longest_wing = heads.back();
            }
            if (heads.front().block_length > longest_wing.block_length) {
                longest_wing = heads.front();
            }

            longest_wing.is_connected = false;
            longest_wing.anchor_pos = 0;

            heads = {{}, longest_wing};
            tail = {};
        }

        if (is_hollow[i]) {
            ans[i] = max(ans[i], match_wing(heads.front(), i));
            ans[i] = max(ans[i], match_wing(heads.back(), i));
            ans[i] = max(ans[i], match_wing(tail, i));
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
