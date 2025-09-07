//https://cses.fi/problemset/task/1673

#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

struct Edges{
    int start, end;
    ll len;
};

vector<Edges> e;
vector<ll> results;
vector<vector<int>> adjs;

int n, m;
bool connectedtoo(int start, vector<int> cycle){
    vector<int> visited(n + 1, 0);
    vector<int> q;
    q.push_back(start);

    while(!q.empty()){
        int now = q[q.size() - 1];
        q.pop_back();
        visited[now] = 1;
        
        for(int i = 0; i < adjs[now].size(); i++){
            if(cycle[adjs[now][i]]){
                return 1;
            }
            if(!visited[adjs[now][i]] && adjs[now][i] != 1){
                q.push_back(adjs[now][i]);
                visited[adjs[now][i]] = 1;
            }
        }
    }
    return 0;
}

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("test");
    
    cin >> n >> m;
    results.resize(n + 1, -1e18);
    adjs.resize(n + 1);

    for(int i = 0; i < m; i++){
        int a, b;
        ll c;
        cin >> a >> b >> c;
        e.push_back({a, b, c});
        // adjs[a].push_back(b);
        adjs[b].push_back(a);
    }
    results[1] = 0;
    
    for(int i = 0; i < n - 1; i++){
        bool any = 0;
        for(int j = 0; j < m; j++){
            Edges tmpe = e[j];
            if(results[tmpe.start] != -1e18 && results[tmpe.end] < results[tmpe.start] + tmpe.len){
                results[tmpe.end] = results[tmpe.start] + tmpe.len;
                any = 1;
            }
        }

        if(!any){
            break;
        }
    }

    ll answer = results[n];

    // bool cycle = 0;
    vector<int> cycle(n + 1, 0);
    for(int j = 0; j < m; j++){
        Edges tmpe = e[j];
        if(results[tmpe.start] != -1e18 && results[tmpe.end] < results[tmpe.start] + tmpe.len){
            results[tmpe.end] = results[tmpe.start] + tmpe.len;
            cycle[tmpe.end] = 1;
            cycle[tmpe.start] = 1;
        }
    }

    if(cycle.size() > 0 && (cycle[1] == 1 || connectedtoo(n, cycle))){
        cout << -1 << endl;
    }
    else{
        cout << results[n] << endl;
    }

    return 0;
}