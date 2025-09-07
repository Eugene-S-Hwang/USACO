//Used for finding the shortest path in a graph
// From a single source index to all other nodes
// Able to handle negative edges and detecting negative weight cycles 
//O(VE)

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;

int n, m;
vector<ll> dist;
vector<vector<int>> edges;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("test");
    cin >> n >> m;
    dist.resize(n + 1, 1e18);

    for(int i = 0; i < m; i++){
        int start, end, t;
        cin >> start >> end >> t;
        edges.push_back({start, end, t});
    }

    dist[1] = 0; //whatever starting index


    for(int i = 0; i < n - 1; i++){ //max times it will run is n - 1
        bool any = 0;
        for(int j = 0; j < m; j++){
            int start = edges[j][0], end = edges[j][1], t = edges[j][2];
            if(dist[start] != 1e18 && dist[end] > dist[start] + t){
                dist[end] = dist[start] + t; //edge relaxation
                any = 1;
            }
        }

        if(!any){
            break; //early termination
        }
    }
        

    bool cycle = 0;

    for(int i = 0; i < m; i++){
        int start = edges[i][0], end = edges[i][1], t = edges[i][2];

        if(dist[start] != 1e18 && dist[end] > dist[start] + t){
            cycle = 1; //run edge relaxation one more time and if it updates to a smaller number once more --> negative cycle found
        }
    }

    if(!cycle){
        for(int i = 2; i <= n; i++){
            if(dist[i] == 1e18){
                cout << -1 << endl;
            }
            else{
                cout << dist[i] << endl;
            }
        }
    }
    else{
        cout << -1 << endl;
    }
}