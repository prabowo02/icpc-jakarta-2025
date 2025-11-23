#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include<bits/stdc++.h>
using namespace std;

string S;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cin >> S;
  int V, C, Y, N, G;
  V = C = Y = N = G = 0;
  for (auto &c: S) {
    if (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') V++;
    else if (c == 'Y') Y++;
    else if (c == 'N') N++;
    else if (c == 'G') G++;
    else C++;
  }
  int ans = 0;
  for (int y_voc = 0; y_voc <= Y; y_voc++) {
    for (int ng_con = 0; ng_con <= min(N, G); ng_con++) {
      int voc = V + y_voc;
      int con = C + N + G - ng_con + (Y - y_voc);
      int syl = min(voc, con / 2);
      ans = max(ans, 3 * syl + min(syl * 2, ng_con));
    }
  }
  cout << ans << endl;
  return 0;
}