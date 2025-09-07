import sys
import bisect

# sys.stdin = open("deforestation.in", 'r')

T = int(input())

for _ in range(T):

    n, k = map(int, input().split())

    trees= list(map(int, input().split()))

    trees.sort()

    lst = [1] * n

    th  = 0 
    l = n 

    while l > 0:
        l //= 2
        th += 1
    ts = 2 ** (th+1 )

    leftstartindex = ts//2

    seg_tree = [0] * ts

    for i in range(leftstartindex, leftstartindex + n):
        seg_tree[i] = lst[i - leftstartindex]


    for i in range(ts//2 - 1, 0, -1):
        seg_tree[i] = seg_tree[i*2] + seg_tree[i*2 + 1]


    def findsum(start, end):
        start += leftstartindex
        end += leftstartindex
        sum = 0
        while start <= end:
            if start % 2 == 1:
                sum += seg_tree[start]
                start += 1
            if end % 2 == 0:
                sum += seg_tree[end]
                end -= 1
            start //= 2
            end //= 2
        return sum

    def update(index, value):
        index += leftstartindex
        seg_tree[index] = value
        index //= 2
        while index > 0:
            seg_tree[index] = seg_tree[index * 2] + seg_tree[index * 2 + 1]
            index //= 2
        

    restr = [ [ ] for i in range(n) ]

    for i in range(k):
        l, r, t= map(int, input().split())
        ridx = bisect.bisect_right(trees, r) - 1

        lidx = bisect.bisect_left(trees, l) 
        # lidx = lidx if lidx==0 else lidx - 1

        maxcut = ridx-lidx + 1 - t
        restr[ridx].append((lidx, maxcut))

    stack = []
    ans = 0
    for r in range(n):
        stack.append(r)
        ans += 1
        if len(restr[r])==0:
            continue

        for l, maxcut in restr[r]:
            curr_cut = findsum(l, r)
            
            while curr_cut > maxcut:
                last = stack.pop()
                update(last, 0)
                curr_cut -= 1
                ans -= 1

    print(ans)