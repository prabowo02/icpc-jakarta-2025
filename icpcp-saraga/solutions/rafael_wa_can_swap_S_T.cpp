#include <bits/stdc++.h>
using namespace std;

const int kMAXVAL = 1e9;

int len_s, len_t;

int getCount(const string &s, const string &t) {
  int min_length = kMAXVAL;
  for (char c = 'a'; c <= 'z'; c++) {
    int min_s = kMAXVAL, max_t = kMAXVAL;
    for (int i = 1; i < s.size(); i++) {
      if (s[i] == c) {
        min_s = i;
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
  return min_length;
}

int main() {
  string s, t;
  cin >> s >> t;
  int min_st = getCount(s, t);
  int min_ts = getCount(t, s);

  if (min(min_st, min_ts) == kMAXVAL) {
    cout << -1 << endl;
    return 0;
  }  else if (min_ts < min_st) {
    swap(s, t);
  }

  // To fix len_s and len_t
  getCount(s, t);
  cout << s.substr(0, len_s) <<  t.substr(t.size() - len_t, len_t) << endl;
}
