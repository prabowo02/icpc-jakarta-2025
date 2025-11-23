#include <bits/stdc++.h>

using namespace std;

const int MXN = 3e5;

int N, fenwick[MXN + 69];

inline void fenwickUpd(int x, int w)
{
	for(int fi = x; fi <= N; fi += fi & -fi)
	{
		fenwick[fi] += w;
	}
}

inline int fenwickQry(int lb, int rb)
{
	int sum = 0;
	for(int fi = rb; fi > 0; fi -= fi & -fi)
	{
		sum += fenwick[fi];
	}
	for(int fi = lb - 1; fi > 0; fi -= fi & -fi)
	{
		sum -= fenwick[fi];
	}
	return sum;
}

int main()
{
	int M;
	scanf("%d%d", &N, &M);
	
	int A[N + 69];
	for(int i = 1; i <= N; i++)
	{
		scanf("%d", A + i);
	}
	
	int last[M + 69];
	for(int i = 1; i <= M; i++)
	{
		last[i] = 0;
	}
	
	long long ans = 0;
	int cnt = 0;
	for(int i = 1; i <= N; i++)
	{
		ans += fenwickQry(last[A[i]] + 1, i - 1);
		
		if(last[A[i]] == 0)
		{
			cnt++;
		}
		else
		{
			fenwickUpd(last[A[i]], -1);
		}
		last[A[i]] = i;
		fenwickUpd(i, 1);
	}
	ans += (long long) cnt * (M - cnt) + (long long) cnt * (cnt - 1) / 2;
	printf("%lld\n", ans);
}
