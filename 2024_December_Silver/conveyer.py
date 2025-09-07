import sys
from collections import deque

sys.stdin = open('conveyer.in', 'r')

N, Q = map(int, input().split())

grid = [ [-1] * N for _ in range(N) ]
queries = []
idx = 0

for _ in range(Q):
    alls = input().split()
    r = int(alls[0]) - 1
    c = int(alls[1]) - 1
    t = alls[2]
    queries.append((r, c, t))

print(queries)


for r, c, t in queries:
    grid[r][c] = t

print(grid)

adj = [[] for _ in range(N*N)]

def in_bounds(rr, cc):
    return 0 <= rr < N and 0 <= cc < N

def cell_index(r, c):
    return r*N + c

# Build adjacency for the "final" grid (after day Q)
for r in range(N):
    for c in range(N):
        # We want to add (nr,nc) -> (r,c) if (nr,nc) "can" point to (r,c)
        # So let's just check the neighbors (nr,nc) around (r,c):
        # Left neighbor: (r, c-1)
        if c-1 >= 0:
            nr, nc = r, c-1
            if grid[nr][nc] == -1 or grid[nr][nc] == 'R':  # '?' or 'R'
                adj[cell_index(r,c)].append(cell_index(nr,nc))
        # Right neighbor: (r, c+1)
        if c+1 < N:
            nr, nc = r, c+1
            if grid[nr][nc] == -1 or grid[nr][nc] == 'L':  # '?' or 'L'
                adj[cell_index(r,c)].append(cell_index(nr,nc))
        # Up neighbor: (r-1, c)
        if r-1 >= 0:
            nr, nc = r-1, c
            if grid[nr][nc] == -1 or grid[nr][nc] == 'D':  # '?' or 'D'
                adj[cell_index(r,c)].append(cell_index(nr,nc))
        # Down neighbor: (r+1, c)
        if r+1 < N:
            nr, nc = r+1, c
            if grid[nr][nc] == -1 or grid[nr][nc] == 'U':  # '?' or 'U'
                adj[cell_index(r,c)].append(cell_index(nr,nc))

print(adj)

escapable = [False]*(N*N)
queue = deque()
total_cells = N*N

def leads_out(r, c, t):
    """Check if a cell (r,c) with direction t leads outside immediately."""
    if t == 'L' and c == 0: return True
    if t == 'R' and c == N-1: return True
    if t == 'U' and r == 0: return True
    if t == 'D' and r == N-1: return True
    return False

for r in range(N):
    for c in range(N):
        idx_c = cell_index(r,c)
        if grid[r][c] == -1:
            # "?" cell
            # If it's on boundary, it can choose to direct outside => escapable
            if r == 0 or r == N-1 or c == 0 or c == N-1:
                escapable[idx_c] = True
                queue.append(idx_c)
        else:
            # A fixed belt L,R,U,D
            if leads_out(r,c,grid[r][c]):
                escapable[idx_c] = True
                queue.append(idx_c)


# BFS in reverse graph
while queue:
    cur = queue.popleft()
    # For each predecessor 'p' that can point to 'cur':
    for p in adj[cur]:
        if not escapable[p]:
            # p can become escapable if it is "?" OR if it is assigned direction specifically pointing to 'cur'.
            pr, pc = divmod(p, N)
            if grid[pr][pc] == -1:
                # "?" can choose to point to 'cur'
                escapable[p] = True
                queue.append(p)
            else:
                # assigned direction must specifically lead to cur
                # let's see if grid[pr][pc] leads to (cur)
                dir_t = grid[pr][pc]
                # the cell (pr, pc) leads to one neighbor
                nr, nc = pr, pc
                if dir_t == 'L': nc -= 1
                elif dir_t == 'R': nc += 1
                elif dir_t == 'U': nr -= 1
                elif dir_t == 'D': nr += 1
                # check if that leads to (cur)
                if 0 <= nr < N and 0 <= nc < N:
                    if cell_index(nr,nc) == cur:
                        escapable[p] = True
                        queue.append(p)
                else:
                    # if it leads outside the grid, we would have marked p escapable earlier
                    pass

answer = [0]*(Q+1)
esc_count = sum(escapable)
answer[Q] = total_cells - esc_count  # forced = total - escapable

# Now process queries in reverse
for day in range(Q-1, -1, -1):
    # "undo" the day+1-th query (i.e. queries[day], since day is 0-based)
    r, c, t = queries[day]
    idx_c = cell_index(r,c)
    # that cell becomes "?" now
    grid[r][c] = -1
    
    # We'll need to rebuild adjacency for the cell (r,c), because it is no longer forced to 't'.
    # Before: it was a forced direction, so the adjacency for the cell it pointed to might exclude or specifically handle (r,c).
    # Now: (r,c) can point to any neighbor if it chooses. That means (r,c) can appear in the adjacency list of potential neighbors.
    # However, we've already stored adjacency in `adj[...].` That structure must be updated for the cell (r,c).
    # But a simpler approach: we know that adjacency[*][ (r,c) ] doesn't need to change.  Instead, the adjacency[*] for this cell 
    # is the *reverse* perspective. The BFS only depends on "who can point to me?" not "where do I point?" 
    # The local BFS update is:
    #   If (r,c) was not escapable before, let's check if it can become escapable now.
    
    if not escapable[idx_c]:
        # check if (r,c) is boundary => it can direct out
        boundary_escape = (r == 0 or r == N-1 or c == 0 or c == N-1)
        if boundary_escape:
            escapable[idx_c] = True
            queue.append(idx_c)
        else:
            # If it's not boundary, it might still become escapable if it can point to an already escapable neighbor
            # We'll do a direct check:
            # Up to 4 possible directions
            # If any neighbor is escapable, this cell is escapable
            could_escape = False
            directions = [(0,-1),(0,1),(-1,0),(1,0)]
            for dr, dc in directions:
                nr, nc = r + dr, c + dc
                if 0 <= nr < N and 0 <= nc < N:
                    if escapable[cell_index(nr,nc)]:
                        could_escape = True
                        break
            if could_escape:
                escapable[idx_c] = True
                queue.append(idx_c)
    
    # BFS update after flipping (r,c) to "?"
    while queue:
        cur = queue.popleft()
        for p in adj[cur]:
            if not escapable[p]:
                pr, pc = divmod(p, N)
                if grid[pr][pc] == -1:
                    # "?" => can choose to point to 'cur'
                    escapable[p] = True
                    queue.append(p)
                else:
                    # must check if assigned direction actually leads to 'cur'
                    dir_t = grid[pr][pc]
                    nr, nc = pr, pc
                    if dir_t == 'L': nc -= 1
                    elif dir_t == 'R': nc += 1
                    elif dir_t == 'U': nr -= 1
                    elif dir_t == 'D': nr += 1
                    if 0 <= nr < N and 0 <= nc < N:
                        if cell_index(nr,nc) == cur:
                            escapable[p] = True
                            queue.append(p)
                    else:
                        # leads outside => would have been escapable from the start
                        pass

    esc_count = sum(escapable)  # could optimize by tracking counts, but sum(...) is simpler
    answer[day] = total_cells - esc_count

# Print answers in forward order
print("\n".join(map(str, answer[1:])))