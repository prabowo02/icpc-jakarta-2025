#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;

    vector<int> W(N);
    for (int i = 0; i < N; i++) cin >> W[i];

    vector<int> dp_left(N);
    for (int i = 0; i < N; i++) {
        if (i == 0) dp_left[i] = min(1, W[i]);
        else dp_left[i] = min(dp_left[i - 1] + 1, W[i]);
    }

    vector<int> dp_right(N);
    for (int i = N - 1; i >= 0; i--) {
        if (i == N - 1) dp_right[i] = min(1, W[i]);
        else dp_right[i] = min(dp_right[i + 1] + 1, W[i]);
    }

    int ans = 0;
    for (int i = 0; i < N; i++) {
        ans = max(ans, min(dp_left[i], dp_right[i]));
    }

    cout << ans << endl;
}
