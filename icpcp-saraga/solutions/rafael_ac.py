import string

kMAXVAL = (int)(1e9)

def solve(s, t):
  min_length = kMAXVAL
  len_s = 0
  len_t = 0
  for c in string.ascii_lowercase:
    min_s = kMAXVAL
    max_t = kMAXVAL
    for i in range(len(s)):
      if s[i] == c:
        min_s = i
        break
    
    for i in range(len(t)):
      if t[i] == c:
        max_t = i
    
    if min_s == kMAXVAL or max_t == kMAXVAL:
      continue

    if min_length > min_s + max_t:
      min_length = min_s + max_t
      len_s = min_s
      len_t = max_t
  if min_length == kMAXVAL:
    return "-1"
  else:
    return s[:len_s] + t[len(t) - len_t:]


s = input()
t = input()

print(solve(s, t))
