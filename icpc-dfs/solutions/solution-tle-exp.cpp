#include <bits/stdc++.h>
using namespace std;

const int N = 20;
const int MOD = 998'244'353;

int dp[1 << N];
int n;
int arr[N];

void read() {
    cin >> n;
    for (int i = 0 ; i < n ; i++) {
        cin >> arr[i];
    }
}

// mask represents "active" nodes (node in the current DFS path), except for the root
// if the i-th bit is active, then node arr[i] is in the DFS path
// we do it this way since the order of nodes in the path is important
int solve(int mask) {
    int cur = n;
    while ((mask & (1 << cur)) == 0) cur--;
    cur++;

    if (cur == n) return 1; // finished
    
    int &ret = dp[mask];
    if (ret != -1) return ret;
    ret = 0;

    int mayConnectAncestor = 0;
    int tmpMask = 0; // to calculate next mask
    for (int i = 0 ; i < cur ; i++) {
        if ((mask & (1 << i)) == 0) continue;
        
        if (arr[i] < arr[cur]) {
            // make current node the sibling of arr[i]
            // we can choose a subset of 2^{mayConnectAncestor} as additional edges
            int newMask = tmpMask | (1 << cur);
            int ways = (1ll << mayConnectAncestor) * solve(newMask) % MOD; 
            ret = (ret + ways) % MOD;
            
            // in DFS tree we can only connect to the ancestor, and in this DFS,
            // we can only do so if the ID of the ancestor's last child is lower than the current node
            // (otherwise we should traverse the current node first instead)
            mayConnectAncestor++;
        }

        tmpMask |= (1 << i);
    }

    // make current node the first child of the last node in the DFS path
    int newMask = mask | (1 << cur);
    int ways = (1ll << mayConnectAncestor) * solve(newMask) % MOD;
    ret = (ret + ways) % MOD;

    return ret;
}

int work() {
    memset(dp, -1, sizeof dp);
    return solve(1 << 1); // start with second node as the only active node 
}

int main() {
    read();
    int ret = work();
    cout << ret << "\n";
    return 0;
}
