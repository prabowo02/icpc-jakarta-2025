#include <bits/stdc++.h>

using namespace std;

const int MOD = 998244353;

int pw(int x, int y)
{
  if(y == 0)
  {
    return 1;
  }
  
  int ret = pw(x, y / 2);
  ret = (long long)ret * ret % MOD;
  if(y % 2 == 1)
  {
    ret = (long long)ret * x % MOD;
  }
  return ret;
}

int main()
{
  int T;
  scanf("%d", &T);
  for(int tc = 0; tc < T; tc++)
  {
    int M, D;
    scanf("%d%d", &M, &D);
    printf("%d\n", (pw(M + 1, D / 2) + pw(M + 1, (D - 1) / 2)) % MOD);
  }
}
