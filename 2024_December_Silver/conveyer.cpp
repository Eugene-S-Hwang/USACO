#include <iostream>
#include <vector>
#include <cmath>
#include <deque>

using namespace std;
typedef pair<int, int> pii;
typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n, q;

int cell_index(int r, int c){
    return r * n + c;
}

int main(){
    ios_base::sync_with_stdio(false);
	cin.tie(0);
	// setIO("conveyer");

    cin >> n >> q;
    vector<vector<char>> grid(n, vector<char>(n, '?'));
    vector<vector<int>> qs;
    int indx = 0;

    for(int i = 0; i < q; i++){
        int r, c;
        char t;
        cin >> r >> c >> t;
        r--;
        c--;
        qs.push_back({r, c, t});
        grid[r][c] = t;
    }

    vector<vector<int>> adj(n * n);

    for(int r = 0; r < n; r++){
        for(int c = 0; c < n; c++){
            if(c - 1 >= 0){
                int nr = r, nc = c - 1;
                if(grid[nr][nc] == '?' || grid[nr][nc] == 'R'){
                    adj[cell_index(r, c)].push_back(cell_index(nr, nc));
                }
            }
            if(c + 1 < n){
                int nr = r, nc = c + 1;
                if(grid[nr][nc] == '?' || grid[nr][nc] == 'L'){
                    adj[cell_index(r, c)].push_back(cell_index(nr, nc));
                }
            }
            if(r - 1 >= 0){
                int nr = r - 1, nc = c;
                if(grid[nr][nc] == '?' || grid[nr][nc] == 'D'){
                    adj[cell_index(r, c)].push_back(cell_index(nr, nc));
                }
            }
            if(r + 1 < n){
                int nr = r + 1, nc = c;
                if(grid[nr][nc] == '?' || grid[nr][nc] == 'U'){
                    adj[cell_index(r, c)].push_back(cell_index(nr, nc));
                }
            }
        }
    }

    vector<int> escape(n * n, 0);
    deque<int> que;
    int total = n * n;

    for(int r = 0; r < n; r++){
        for(int c = 0; c < n; c++){
            int cidx = cell_index(r, c);
            if(grid[r][c] == '?'){
                if(r == 0 || r == n - 1 || c == 0 || c == n - 1){
                    escape[cidx] = 1;
                    que.push_back(cidx);
                }
            }
            else{
                if((grid[r][c] == 'L' && c == 0) || \
                (grid[r][c] == 'R' && c == n - 1) || \
                (grid[r][c] == 'D' && r == n - 1) || \
                (grid[r][c] == 'U' && r == 0)){
                    escape[cidx] = 1;
                    que.push_back(cidx);
                }
            }
        }
    }

    while(!que.empty()){
        int cur = que.front();
        que.pop_front();

        for(int p : adj[cur]){
            if(!escape[p]){
                int pr = p / n, pc = p % n;
                if(grid[pr][pc] == '?'){
                    escape[p] = 1;
                    que.push_back(p);
                }
                else{
                    char pt = grid[pr][pc];
                    int nr = pr, nc = pc;

                    if(pt == 'L'){
                        nc--;
                    }
                    else if(pt == 'R'){
                        nc++;
                    }
                    else if(pt == 'U'){
                        nr--;
                    }
                    else if(pt == 'D'){
                        nr++;
                    }

                    if(0 <= nr < n && 0 <= nc < n){
                        if(cell_index(nr, nc) == cur){
                            escape[p] = 1;
                            que.push_back(p);
                        }
                    }
                }
            }
        }
    }

    vector<int> result(q + 1, 0);
    int esccount = 0;
    for(int i = 0; i < escape.size(); i++){
        esccount += escape[i];
    }
    
    result[q] = total - esccount;

    for(int d = q - 1; d > -1; d--){
        int r = qs[d][0], c = qs[d][1];
        char t = qs[d][2];
        int cidx = cell_index(r, c);

        grid[r][c] = '?';

        if(!escape[cidx]){
            if(r == 0 || r == n - 1 || c == 0 || c == n - 1){
                escape[cidx] = 1;
                que.push_back(cidx);
            }
            else{
                int check = 0;
                int ar[4] = {0, 0, -1, 1};
                int ac[4] = {1, -1, 0, 0};
                for(int a = 0; a < 4; a++){
                    int nr = r + ar[a], nc = c + ac[a];
                    if(0 <= nr < n && 0 <= nc < n){
                        if(escape[cell_index(nr, nc)]){
                            check =1;
                            break;
                        }
                    }
                }
                if(check){
                    escape[cidx] = 1;
                    que.push_back(cidx);
                }
            }
        }

        while(!que.empty()){
            int cur = que.front();
            que.pop_front();
            for(int p : adj[cur]){
                if(!escape[p]){
                    int pr = p / n, pc = p % n;
                    if(grid[pr][pc] == '?'){
                        escape[p] = 1;
                        que.push_back(p);
                    }
                    else{
                        char pt = grid[pr][pc];
                        int nr = pr, nc = pc;

                        if(pt == 'L'){
                            nc--;
                        }
                        else if(pt == 'R'){
                            nc++;
                        }
                        else if(pt == 'U'){
                            nr--;
                        }
                        else if(pt == 'D'){
                            nr++;
                        }

                        if(0 <= nr < n && 0 <= nc < n){
                            if(cell_index(nr, nc) == cur){
                                escape[p] = 1;
                                que.push_back(p);
                            }
                        }
                    }
                }
            }
        }

        esccount = 0;
        for(int i = 0; i < escape.size(); i++){
            esccount += escape[i];
        }
        result[d] = total - esccount;
    }

    for(int d = 1; d <= q; d++){
        cout << result[d] << '\n';
    }
}