//https://cses.fi/problemset/task/1667

#include <iostream>
#include <vector>
#include <climits>
#include <set>
#include <algorithm>
#include <map>
#include <cmath>
#include <queue>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

const ll mod = 998244353; //1e9 + 7;

int n, m;


int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("test");
    cin >> n >> m;

    vector<vector<int>> rts(n);

    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        a--;
        b--;

        rts[a].push_back(b);
        rts[b].push_back(a);
    }

    queue<int> go;
    vector<int> parent(n, -1), dist(n, INT_MAX);
    dist[0] = 1;
    go.push({0});

    while(!go.empty()){
        int p = go.front();
        go.pop();
        for(int j = 0; j < rts[p].size(); j++){
            if(dist[rts[p][j]] == INT_MAX){
                dist[rts[p][j]] = dist[p] + 1;
                parent[rts[p][j]] = p;
                go.push(rts[p][j]);
            }
        }
    }
    
    if(dist[n - 1] != INT_MAX){
        vector<int> result;
        result.push_back(n - 1);
        int p = n - 1;
        while(parent[p] != -1){
            p = parent[p];
            result.push_back(p);
        }
        cout << dist[n - 1] << '\n';
        for(int i = result.size() - 1; i >= 0; i--){
            cout << result[i] + 1<< ' ';
        }
    }
    else{
        cout << "IMPOSSIBLE" << '\n';
    }
}
