#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
vector<vector<int>> grid(3000, vector<int>(3000));
queue<pii> addcows;
int ax[4] {1, -1, 0, 0};
int ay[4] {0, 0, 1, -1};

void neighbors(int x, int y){
    if(!grid[x][y]){
        return;
    }

    int adj = 0;
    int emptyx, emptyy;
    for(int d = 0; d < 4; d++){
        adj += grid[x + ax[d]][y + ay[d]];
        if(!grid[x + ax[d]][y + ay[d]]){
            emptyx = x + ax[d];
            emptyy = y + ay[d];
        }
    }
    if(adj == 3){
        addcows.push({emptyx, emptyy});
    }
}

int main(){
    // setIO("comfortable");
    cin >> n;

    int total = 0;
    for(int i = 1; i < n + 1; i++){
        int a, b;
        cin >> a >> b;
        a += 1000;
        b += 1000;
        addcows.push({a, b});

        while(!addcows.empty()){
            pii loc = addcows.front();
            addcows.pop();
            if(grid[loc.first][loc.second]){
                continue;
            }
            total++;
            grid[loc.first][loc.second] = 1;

            neighbors(loc.first, loc.second);
            for(int d = 0; d < 4; d++){
                neighbors(loc.first + ax[d], loc.second + ay[d]);
            }
        }

        cout << total - i << endl;
    }
}