import java.io.*;
import java.util.*;

class Saraga {
  private static int kMAXVAL = (int)(1e9);

  public static void main(String[] args) {
    Scanner sc = new Scanner(System.in);
    String s = sc.nextLine();
    String t = sc.nextLine();

    int min_length = kMAXVAL;
    int len_s = 0, len_t = 0;
    for (char c = 'a'; c <= 'z'; c++) {
      int min_s = kMAXVAL, max_t = kMAXVAL;
      for (int i = 1; i < s.length(); i++) {
        if (s.charAt(i) == c) {
          min_s = i;
          break;
        }
      }

      for (int i = 0; i < t.length() - 1; i++) {
        if (t.charAt(i) == c) {
          max_t = t.length() - i;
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
      System.out.println(-1);
    } else {
      System.out.println(s.substring(0, len_s) +
                          t.substring(t.length() - len_t, t.length()));
    }
  }
}
