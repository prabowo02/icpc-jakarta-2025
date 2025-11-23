#include <bits/stdc++.h>

using namespace std;

#define mp make_pair
#define fr first
#define sc second

const int MXA = 2e5, MOD = 998244353, INV2 = 499122177;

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

int N;

inline int calc(int x, int lb, int rb)
{
	int lb2, rb2;
	lb2 = max(lb, 1);
	rb2 = min(rb, N);
	
	int ret = 0;
	if(lb2 < x && x < rb2)
	{
		ret = ((long long)ret + INV2 + MOD - pw(INV2, x - lb2 + 1) + MOD - pw(INV2, rb2 - x + 1) + pw(INV2, rb2 - lb2 + 1)) % MOD;
	}
	if(lb == 0 && x < rb2)
	{
		ret = ((long long)ret + pw(INV2, x - lb) + MOD - pw(INV2, rb2 - lb)) % MOD;
	}
	if(lb2 < x && rb == N + 1)
	{
		ret = ((long long)ret + pw(INV2, rb - x) + MOD - pw(INV2, rb - lb2)) % MOD;
	}
	if(lb == 0 && rb == N + 1)
	{
		ret = (ret + pw(INV2, rb - lb - 1)) % MOD;
	}
	return ret;
}

int main()
{
	scanf("%d", &N);
	
	int A[2][N + 69];
	vector<pair<int, int>> pos[MXA + 69];
	for(int ii = 0; ii < 2; ii++)
	{
		for(int i = 1; i <= N; i++)
		{
			scanf("%d", &A[ii][i]);
			pos[A[ii][i]].push_back({ii, i});
		}
	}
	
	set<int> vis[2], vis2[2];
	for(int ii = 0; ii < 2; ii++)
	{
		vis[ii].insert(0);
		vis[ii].insert(N + 1);
		vis2[ii].insert(0);
		vis2[ii].insert(N + 1);
	}
	
	int ans = 0;
	for(int i = MXA; i > 0; i--)
	{
		for(int j = 0; j < (int)pos[i].size(); j++)
		{
			int r, c;
			r = pos[i][j].fr;
			c = pos[i][j].sc;
			
			set<int>::iterator it = vis[r].lower_bound(c);
			int lb, rb;
			lb = *prev(it);
			rb = *it;
			ans = (ans + (long long)i * calc(c, lb, rb)) % MOD;
			
			it = vis2[!r].lower_bound(c);
			lb = max(lb, *prev(it));
			rb = min(rb, *it);
			if(rb > c)
			{
				ans = (ans + MOD - (long long)i * calc(c, lb, rb) % MOD) % MOD;
			}
			
			vis[r].insert(c);
		}
		for(int j = 0; j < (int)pos[i].size(); j++)
		{
			int r, c;
			r = pos[i][j].fr;
			c = pos[i][j].sc;
			vis2[r].insert(c);
		}
	}
	printf("%d\n", ans);
}
