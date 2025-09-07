#include <iostream>
#include <vector>
#include <string>

using namespace std;

int n, m;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

vector<string> grid;

int dfs(int x, int y, vector<vector<int>> &visited){
    visited[x][y] = 1;
    int xa[4] {1, -1, 0, 0};
    int ya[4] {0, 0, 1, -1};
    for(int i = 0; i < 4; i++){
        int nx = x + xa[i], ny = ya[i] + y;
        if((0 <= nx && nx < n) && (0 <= ny && ny < m) && grid[nx][ny] == '#' && !visited[nx][ny]){
            dfs(nx, ny, visited);
        }
    }

    return 1;
}

int main(){
    // setIO("test");
    cin >> n >> m;

    for(int i = 0; i < n; i++){
        string s;
        cin >> s;
        grid.push_back(s);
    }

    int sqrs = 0;
    int result = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(grid[i][j] == '#'){
                sqrs++;
                vector<vector<int>> visited(n, vector<int>(m, 0));
                int xa[4] {1, -1, 0, 0};
                int ya[4] {0, 0, 1, -1};

                int regions = 0;
                visited[i][j] = 1;
                for(int a = 0; a < 4; a++){
                    int nx = i + xa[a], ny = ya[a] + j;
                    if((0 <= nx && nx < n) && (0 <= ny && ny < m) && grid[nx][ny] == '#' && !visited[nx][ny]){
                        regions += dfs(nx, ny, visited);
                    }
                }

                if(regions > 1){
                    result = 1;
                    break;
                }
            }
        }
        if(result != 0){
            break;
        }
    }

    if(sqrs > 2 && result == 0){
        result = 2;
    }
    else if(result == 0){
        result = -1;
    }

    cout << result << endl;
}