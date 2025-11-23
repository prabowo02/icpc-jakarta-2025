#include <bits/stdc++.h>
using namespace std;

const int kMAXVAL = 1e9;

int main() {
  string s, t;
  cin >> s >> t;
  int min_length = kMAXVAL;
  int len_s, len_t;
  for (char c = 'a'; c <= 'z'; c++) {
    int min_s = kMAXVAL, max_t = kMAXVAL;
    for (int i = 1; i < s.size(); i++) {
      if (s[i] == c) {
        min_s = min(min_s, i);
        break;
      }
    }

    for (int i = 0; i < t.size() - 1; i++) {
      if (t[i] == c) {
        max_t = t.size() - i;
      }
    }

    if (min_s == kMAXVAL || max_t == kMAXVAL) {
      continue;
    }

    if (min_length > min_s + max_t) {
      min_length = min_s + max_t;
      len_s = min_s;
      len_t = max_t;
    }
  }

  if (min_length == kMAXVAL) {
    cout << -1 << endl;
  } else {
    cout << s.substr(0, len_s) <<  t.substr(t.size() - len_t, len_t) << endl;
  }
}
