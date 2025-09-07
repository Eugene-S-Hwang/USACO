//shortest path in a graph
//From a source index to other nodes
//Fastest but is less versatile than bellman-ford (cannot handle negative weight edges)
//O(V + Elog(V))

/*
Having a priority queue of all the paths from starting point and processing the path that is the nearest to starting point
*/

#include <iostream>
#include <vector>
#include <climits>
#include <queue>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef pair<int, int> pii;

int n, m;
vector<vector<pii>> paths;
vector<int> result;

void dijkstra(int start){
    priority_queue<pii, vector<pii>, greater<pii>> q;
    q.push({0, start});
    result[start] = 0;
    vector<int> visited(n, 0);

    while(!q.empty()){
        int l = q.top().first, node = q.top().second;
        q.pop();
        if(visited[node]){
            continue;
        }
        visited[node] = 1;

        for(pii next : paths[node]){
            int nextnode = next.first;
            int val = next.second;
            
            if(result[nextnode] > result[node] + val){
                result[nextnode] = result[node] + val;
                q.push({result[nextnode], nextnode});
            }
        }
    }
}

int main(){
    setIO("test");
    cin >> n >> m;
    paths.resize(n);

    int start;
    cin >> start;
    start--;

    for(int i = 0; i < m; i++){
        int v, e, l;
        cin >> v >> e >> l;
        v--;
        e--;
        paths[v].push_back({e, l});
    }

    result.resize(n, INT_MAX);
    
    dijkstra(start);
    
    for(int i = 0; i < n; i++){
        if(result[i] != INT_MAX){
            cout << result[i] << '\n';
        }
        else{
            cout << "INF" << '\n';
        }
    }
}