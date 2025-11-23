#include <bits/stdc++.h>
using namespace std;

const int N = 505;
const int MOD = 998'244'353;

int dp[N][N];
int cntBigger[N][N];
int pwr[N];

int n;
int arr[N];

void read() {
    cin >> n;
    for (int i = 1 ; i <= n ; i++) {
        cin >> arr[i];
    }
}

void prepare() {
    pwr[0] = 1;
    for (int i = 1 ; i <= n ; i++) {
        for (int j = i ; j <= n ; j++) {
            cntBigger[i][j] = cntBigger[i][j-1] + (arr[i] < arr[j] ? 1 : 0);
        }
        pwr[i] = 2ll * pwr[i-1] % MOD;
    }

    memset(dp, -1, sizeof dp);
}


int solve(int l, int r) { // partition arr[l...r] into subtrees corresponding to arr[l...x1], arr[x1+1...x2], and so on
    if (l >= r) return 1;

    int &ret = dp[l][r];
    if(ret != -1) return ret;

    ret = 0;
    // partition
    for (int k = l ; k < r ; k++) {
        if (arr[l] > arr[k+1]) continue; 

        int newSubTree = solve(l+1, k); // rooted at arr[l], so we want to partition arr[l+1...k] next
        newSubTree = 1ll * newSubTree * pwr[cntBigger[l][k]] % MOD; // we can connect any subset of cntBigger[l][k] with arr[l]

        int rest = solve(k+1, r); // still need to partition arr[k+1...r]
        int ways = 1ll * newSubTree * rest % MOD;
        ret = (ret + ways) % MOD;
    }

    // only one subtree
    {
        int newSubTree = solve(l+1, r);
        newSubTree = 1ll * newSubTree * pwr[cntBigger[l][r]] % MOD;
        ret = (ret + newSubTree) % MOD;
    }

    return ret;
}

int work() {
    int ret = solve(2, n);
    return ret;
}

int main() {
    read();
    prepare();
    int ret = work();
    cout << ret << "\n";
    return 0;
}
