#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef long long ll;

int n, m;
vector<vector<int>> pts;
vector<vector<int>> connected;
vector<int> visited;

ll dfs(int a){
    vector<int> q;
    q.push_back(a);
    ll maxx = 0, minx = 1e8, maxy = 0, miny = 1e8;
    while(!q.empty()){
        int indx = q[q.size() - 1];
        q.pop_back();
        visited[indx] = 1;
        int x = pts[indx][0], y = pts[indx][1];
        maxx = x > maxx ? x : maxx;
        minx = x < minx ? x : minx;
        maxy = y > maxy ? y : maxy;
        miny = y < miny ? y : miny;
        for(int i = 0; i < connected[indx].size(); i++){
            int b = connected[indx][i];
            if(!visited[b]){
                q.push_back(b);
                visited[b] = 1;
            }
        }
    }
    return 2 * (maxx - minx) + 2 * (maxy - miny);
}

int main(){
    setIO("fenceplan");
    cin >> n >> m;
    connected.resize(n);
    visited.resize(n, 0);

    for(int i = 0; i < n; i++){
        int a, b;
        cin >> a >> b;
        pts.push_back({a, b});
    }
    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        connected[a - 1].push_back(b - 1);
        connected[b - 1].push_back(a - 1);
    }
    
    ll result = 4e8;
    for(int i = 0; i < n; i++){
        if(!visited[i]){
            ll tmp = dfs(i);
            result = tmp < result ? tmp : result;
        }
    }

    cout << result << endl;

}