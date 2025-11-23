for _ in range(int(input())):
    M, D, MOD = [int(s) for s in input().split()] + [998244353]
    print((pow(M + 1, D // 2, MOD) + pow(M + 1, (D - 1) // 2, MOD)) % MOD)
