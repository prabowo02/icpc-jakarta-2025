#include <bits/stdc++.h>

int main() {
  int N;
  scanf("%d", &N);

  int game = 0;
  for (int i = 0; i < N; ++i) {
    int R, C;
    scanf("%d %d", &R, &C);
    game ^= (R | C) & -(R | C);
  }

  if (game == 0) {
    printf("Kami\n");
  } else {
    printf("Kita\n");
  }
  return 0;
}
