#include <iostream>
#include <vector>
#include <set>

using namespace std;

string res = "YES";

void dfs(int v, int xy, vector<int> &verticies, vector<vector<int>> &edges, vector<int> &visited){
    if(visited[v]){
        if(xy != verticies[v]){
            res = "NO";
            return;
        }
        return;
    }
    if(res == "NO"){
        return;
    }
    verticies[v] = xy;
    visited[v] = 1;
    for(int i = 0; i < edges[v].size(); i++){
        dfs(edges[v][i], !xy, verticies, edges, visited);
    }
}

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

int main(){
    setIO("test");
    int t;
    cin >> t;
    for(int i = 0; i < t; i++){
        int v, e;
        cin >> v >> e;
        
        vector<vector<int>> edges(v);
        
        for(int i = 0; i < e; i++){
            int a, b;
            cin >> a >> b;
            a--;
            b--;
            edges[a].push_back(b);
            edges[b].push_back(a);
        }
        res = "YES";
        vector<int> verticies(v, -1);
        vector<int> visited(v, 0);
        for(int i = 0; i < v; i++){
            if(res == "YES" && !visited[i]){
                dfs(i, 0, verticies, edges, visited);
            }
        }

        cout << res << endl;
    }
}