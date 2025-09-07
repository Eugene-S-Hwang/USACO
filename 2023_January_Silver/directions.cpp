#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_set>
#include <algorithm>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef long long ll;

int n;
vector<vector<ll>> grid;
vector<vector<ll>> sz(1501,vector<ll>(1501,0));

// int root(int indx){
//     while(par[indx] != indx){
//         indx = par[indx];
//     }
//     return indx;
// }

// void dfs(int indx, int add){
//     int r = indx / (n + 1), c = indx % (n + 1);
//     if(r == n || c == n){
//         return;
//     }
//     if(grid[r][c] == 1){
//         if(sz[r * (n + 1) + c + 1] <= 1){
//             add++;
//         }
//         sz[r * (n + 1) + c + 1] += add;
//         par[indx] = indx + 1;
//         dfs(r * (n + 1) + c + 1, add);
//     }
//     else{
//         if(sz[(r + 1) * (n + 1) + c] <= 1){
//             add++;
//         }
//         sz[(r + 1)*(n + 1) + c] += add;
//         par[indx] = (r + 1) * (n + 1) + c;
//         dfs((r + 1) * (n + 1) + c, add);
//     }
// }

ll compute(){
    ll result = 0;
    for(int i = 0; i < n; i++){
        result += grid[i][n] * sz[i][n];
        result += grid[n][i] * sz[n][i];
    }
    return result;
}

void update(int r, int c, ll change){
    sz[r][c] += change;
    if(r == n || c == n){
        return;
    }
    if(grid[r][c] == 1){
        update(r, c + 1, change);
    }
    else{
        update(r+1,c,change);
    }
}

int main(){
    // setIO("directions");
    cin >> n;
    grid.resize(n + 1, vector<ll>(n + 1));

    for(int i = 0; i < n; i++){
        string d;
        cin >> d;
        for(int j = 0; j < n; j++){
            if(d[j] == 'R'){
                grid[i][j] = 1;
            }
            else{
                grid[i][j] = 0;
            }
        }
        
        ll c;
        cin >> c;
        grid[i][n] = c;
    }

    for(int i = 0; i < n; i++){
        ll c;
        cin >> c;
        grid[n][i] = c;
    }
    
    // int result = 0;
    // for(int i = 0; i < n; i++){
    //     for(int j = 0; j < n; j++){
    //         if(par[i * (n + 1) + j] == -1){
    //             dfs(i * (n + 1) + j, 0);
    //             int c= root(i * (n + 1) + j);
    //             int cost = grid[c / (n + 1)][c % (n + 1)];
    //             result += sz[c]* cost ;
    //         }
    //     }
    // }
    for(int i = 0; i < n + 1; i++){
        for(int j = 0; j < n + 1; j++){
            if(i != n && j != n){
                sz[i][j] = 1;
            }
            if(i != 0 &&grid[i - 1][j] == 0){
                sz[i][j] += sz[i - 1][j];
            }
            if(j != 0 && i != n && grid[i][j - 1] == 1){
                sz[i][j] += sz[i][j - 1];
            }
        }
    }

    cout << compute() << endl;

    int q;
    cin >> q;
    for(int i = 0; i < q; i++){
        int r, c;
        cin >> r >> c;
        r--;
        c--;
        
        ll change = sz[r][c];
        update(r, c, -change);
        grid[r][c] = !grid[r][c];
        update(r, c, change);

        cout << compute() << endl;
    }
}