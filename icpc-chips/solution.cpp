#include <bits/stdc++.h>

using namespace std;

const int MXN = 5, MXM = 1e5;

int N, M, Q;
long long A[MXN][MXM + 69];

struct val
{
  long long cnt[1 << MXN - 1];
  int carry[1 << MXN - 1];
};

struct segtree
{
  int l, r;
  val ans;
  segtree *lef, *rig;
  
  inline val mrg(val val1, val val2)
  {
    val ret;
    for(int msk = 0; msk < 1 << N - 1; msk++)
    {
      ret.cnt[msk] = val1.cnt[msk] + __builtin_popcount(val1.carry[msk]) + val2.cnt[val1.carry[msk]];
      ret.carry[msk] = val2.carry[val1.carry[msk]];
    }
    return ret;
  }
  inline void calcLeaf()
  {
    for(int msk = 0; msk < 1 << N - 1; msk++)
    {
      ans.cnt[msk] = 0;
      ans.carry[msk] = 0;
      
      long long c = 0;
      for(int i = 0; i < N - 1; i++)
      {
        c += A[i][l] + (msk >> i & 1);
        ans.cnt[msk] += c / 2;
        ans.carry[msk] |= c % 2 << i;
        c /= 2;
      }
      ans.cnt[msk] += (A[N - 1][l] + c) * (M - l);
    }
  }
  void bld(int lb, int rb)
  {
    l = lb;
    r = rb;
    if(l == r)
    {
      calcLeaf();
    }
    else
    {
      int mid = (l + r) / 2;
      lef = new segtree;
      rig = new segtree;
      lef->bld(l, mid);
      rig->bld(mid + 1, r);
      ans = mrg(lef->ans, rig->ans);
    }
  }
  void upd(int x, int y, int w)
  {
    if(l > y || r < y);
    else if(l == y && r == y)
    {
      A[x][y] += w;
      calcLeaf();
    }
    else
    {
      lef->upd(x, y, w);
      rig->upd(x, y, w);
      ans = mrg(lef->ans, rig->ans);
    }
  }
}
seg;

int main()
{
  scanf("%d%d%d", &N, &M, &Q);
  for(int i = 0; i < N; i++)
  {
    for(int j = 1; j <= M; j++)
    {
      scanf("%lld", &A[i][j]);
    }
  }
  
  seg.bld(1, M);
  
  for(int i = 0; i < Q; i++)
  {
    int X, Y, W;
    scanf("%d%d%d", &X, &Y, &W);
    X--;
    seg.upd(X, Y, W);
    printf("%lld\n", seg.ans.cnt[0]);
  }
}
