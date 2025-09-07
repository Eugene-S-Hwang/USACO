//https://cses.fi/problemset/task/1671

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef long long ll;
typedef pair<ll, ll> pii;

int n, m;
vector<ll> result;
vector<vector<pii>> adj;

void dijkstra(int start){
    priority_queue<pii, vector<pii>, greater<pii>> paths;
    paths.push({0, start});
    result[1] = 0;
    vector<int> visited(n + 1, 0);

    while(!paths.empty()){
        int now = paths.top().second;
        paths.pop();

        if(visited[now]){
            continue;
        }
        visited[now] = 1;

        for(int i = 0; i < adj[now].size(); i++){
            int next = adj[now][i].first, len = adj[now][i].second;
            if(result[next] > result[now] + len){
                result[next] = result[now] + len;
                paths.push({result[next], next});
            }
        }
    }
}

int main(){
    cin >> n >> m;
    adj.resize(n + 1);
    result.resize(n + 1, 1e18);

    for(int i = 0; i < m; i++){
        ll a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    dijkstra(1);

    for(int i = 1; i < n + 1; i++){
        cout << result[i] << " ";
    }
}