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
  for (int ng_con = 0; ng_con <= min(N, G); ng_con++) {
    int voc = V;
    int con = C + N + G + Y - ng_con;
    int y_voc = min(Y, (con - voc * 2) / 3);  // y_voc can be negative
    int syl = min(voc + y_voc, (con - y_voc) / 2);
    ans = max(ans, 3 * syl + min(syl * 2, ng_con));
  }
  cout << ans << endl;
  return 0;
}