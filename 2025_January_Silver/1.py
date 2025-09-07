import bisect
from collections import defaultdict

n = int(input())
a = list(map(int, input().split()))
b = list(map(int, input().split()))

val_map = defaultdict(list)
for pos in range(n):
    v = a[pos]
    val_map[v].append(pos + 1)

prep = {}
for v in val_map:
    lst = sorted(val_map[v])
    pref = [0]
    for j in lst:
        pref.append(pref[-1] + j)
    
    suff = [0] * (len(lst) + 1)
    for i in range(len(lst) - 1, -1, -1):
        suff[i] = suff[i + 1] + (n + 1 - lst[i])
    
    prep[v] = (lst, pref, suff)

result = 0

for i in range(1, n + 1):
    bi = b[i - 1]
    if a[i - 1] == bi:
        term1 = (i - 1) * i // 2 + (n - i) * (n - i + 1) // 2
    else:
        term1 = 0
    
    result += term1
    
    if bi not in prep:
        continue
    lst, pref, suff = prep[bi]
    
    k = n - i
    max_j = min(i - 1, k)
    count1 = bisect.bisect_right(lst, max_j)
    sum1 = pref[count1]
    count_i = bisect.bisect_left(lst, i)
    count2 = max(0, count_i - count1)
    tmp1 = sum1 + count2 * (n - i + 1)
    
    m = n - i + 1
    start = bisect.bisect_left(lst, i)
    split = bisect.bisect_right(lst, m, start)
    count3 = split - start
    sum_suff_part = suff[split]
    tmp2 = i * count3 + sum_suff_part
    
    result += tmp1 + tmp2

print(result)