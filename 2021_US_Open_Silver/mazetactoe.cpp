#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
int bessx, bessy;
vector<vector<string>> grid;
vector<vector<vector<int>>> visited;
unordered_set<int> answers;
int pow3[10];

bool win(int b){
    vector<vector<int>> cells(3, vector<int>(3));
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            cells[i][j] = b % 3;
            b /= 3;
        }
    }
    for(int r = 0; r < 3; r++){
        if(cells[r][0] == 1 && cells[r][1] == 2 && cells[r][2] == 2){
            return 1;
        }
        if(cells[r][0] == 2 && cells[r][1] == 2 && cells[r][2] == 1){
            return 1;
        }
    }
    for(int c = 0; c < 3; c++){
        if(cells[0][c] == 1 && cells[1][c] == 2 && cells[2][c] == 2){
            return 1;
        }
        if(cells[0][c] == 2 && cells[1][c] == 2 && cells[2][c] == 1){
            return 1;
        }
    }

    if(cells[0][0] == 1 && cells[1][1] == 2 && cells[2][2] == 2){
        return 1;
    }
    if(cells[0][0] == 2 && cells[1][1] == 2 && cells[2][2] == 1){
        return 1;
    }
    if(cells[2][0] == 1 && cells[1][1] == 2 && cells[0][2] == 2){
        return 1;
    }
    if(cells[2][0] == 2 && cells[1][1] == 2 && cells[0][2] == 1){
        return 1;
    }
    return 0;
}

void dfs(int x, int y, int b){
    if(visited[x][y][b]){
        return;
    }
    visited[x][y][b] = 1;
    if(grid[x][y][0] == 'M' || grid[x][y][0] == 'O'){
        int r = grid[x][y][1] - '1', c = grid[x][y][2]-'1', indx = r * 3 + c;
        int curr_char = (b / pow3[indx]) % 3; 
        if(curr_char == 0){
            int new_char = grid[x][y][0] == 'M' ? 1 : 2;
            b = (b%pow3[indx]) + new_char * pow3[indx] + (b - b % pow3[indx+1]);
            if(!visited[x][y][b] && win(b)){
                answers.insert(b);
                return;
            }
            visited[x][y][b] = 1;
        }
    }

    if(grid[x - 1][y][0] != '#'){
        dfs(x-1, y, b);
    }
    if(grid[x + 1][y][0] != '#'){
        dfs(x+1, y, b);
    }
    if(grid[x][y - 1][0] != '#'){
        dfs(x, y - 1, b);
    }
    if(grid[x][y + 1][0] != '#'){
        dfs(x, y + 1, b);
    }
}

int main(){
    // setIO("mazetactoe");
    cin >> n;
    grid.resize(n);
    visited.resize(n, vector<vector<int>>(n, vector<int>(19683)));
    for(int i = 0; i < n; i++){
        string row;
        cin >> row;
        for(int j = 0; j < 3 * n; j += 3){
            grid[i].push_back(row.substr(j, 3));
            if(row[j] == 'B'){
                bessx = i;
                bessy = j / 3;
            }
        }
    }
    pow3[0] = 1;
    for(int i = 1; i < 10; i++){
        pow3[i] = pow3[i - 1] * 3;
    }

    dfs(bessx, bessy, 0);

    cout << answers.size() << endl;
}