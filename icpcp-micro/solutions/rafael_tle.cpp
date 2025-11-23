#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2,popcnt,lzcnt,abm,bmi,bmi2,fma,tune=native")
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 300000;
vector<int> pos[N + 5];
set<int> distinct;

int count(int u, int v) {
  int posu = 0, posv = 0;
  int cnt = 0;
  int lastdig = 0;
  while(1) {
    for ( ; posu < pos[u].size() && pos[u][posu] <= lastdig; posu++); 
    if (posu == pos[u].size()) {
      break;
    } else {
      lastdig = pos[u][posu];
      cnt++;
    }
    swap(posu, posv);
    swap(u, v);
  }
  return cnt;
}

int main() {
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    int x;
    cin >> x;
    pos[x].push_back(i);
    distinct.insert(x);
  }

  vector<int> nums(distinct.begin(), distinct.end());

  ll total = 0;
  for (int i = 0; i < nums.size(); i++) {
    for (int j = i + 1; j < nums.size(); j++) {
      total += max(count(nums[i], nums[j]), count(nums[j], nums[i]));
    }
  }
  total += (ll)(m - nums.size()) * nums.size();
  cout << total << endl;
}