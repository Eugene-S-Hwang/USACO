def zigzag(width, left, right, m, n):
    row = 1
    col = 1
    num = 1
    l_limit = 1
    r_limit = width
    l_add = left
    r_add = -right
    d = left + right
    dirc = 1
    mrow, mcol = -1, -1
    nrow, ncol = -1, -1
    while(mrow == -1 or nrow == -1):
        if num == m:
            mrow = row
            mcol = col
        elif num == n:
            nrow = row
            ncol = col
        col += dirc
        num += 1
        if col > r_limit:
            r_limit += r_add
            l_limit += l_add
            if r_limit - l_limit < d or r_limit - l_limit + 1 == width:
                r_add = -r_add
                l_add = -l_add
            col = r_limit
            dirc = -dirc
            row += 1
        
        elif col < l_limit:
            r_limit += r_add
            l_limit += l_add
            if r_limit - l_limit < d or r_limit - l_limit + 1 == width:
                r_add = -r_add
                l_add = -l_add
            col = l_limit
            dirc = -dirc
            row += 1
    
    return abs(mrow - nrow) + abs(mcol - ncol)

# f = open("test.in", 'r')
# for i in range(13):
#     t = f.readline().strip()
#     width, left, right, m, n = list(map(int, t.split()))
#     print(zigzag(width, left, right, m, n))