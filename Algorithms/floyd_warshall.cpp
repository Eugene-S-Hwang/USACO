//Finding shortest path between two nodes
//Finds path between every single pair of nodes (not from a single source node)
//Slow but finds more possible paths than dijsktra or bellman-ford
//O(v^3)

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    int n, m;
    cin >> n >> m;

    vector<vector<int>> dist(n, vector<int>(n, 1e9));
    for(int i = 0; i < n; i++){
        dist[i][i] = 0;
    }

    for(int i = 0; i < m; i++){
        int a, b, t;
        cin >> a >> b >> t;
        a--;
        b--;
        if(dist[a][b] > t){
            dist[a][b] = t;
        }
        
    }

    for(int k = 0; k < n; k++){
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(dist[i][j] != 1e9){
                cout << dist[i][j] << " ";
            }
            else{
                cout << 0 << " ";
            }
        }
        cout << '\n';
    }
}