#include <iostream>
#include <vector>
#include <cmath>
#include <numeric>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

void dfs(vector<vector<int>> &roads, vector<int> &roots, int r, int b){
    for(int child: roads[b]){
        if(roots[child] != r){
            roots[child] = r;
            dfs(roads, roots, r, child);
        }
    }
}

int main(){
    // setIO("connecting");
    int t;
    cin >> t;

    for(int i = 0; i < t; i++){
        int n, m;
        cin >> n >> m;
        vector<vector<int>> roads(n), components(n);
        vector<int> roots;
        for(int i = 0; i < n; i++){
            roots.push_back(i);
        }

        for(int i = 0; i < m; i++){
            int a, b;
            cin >> a >> b;
            a--;
            b--;
            roads[a].push_back(b);
            roads[b].push_back(a);
        }

        for(int i = 0; i < n; i++){
            if(roots[i] == i){
                dfs(roads, roots, i, i);
            }
        }

        if(roots[n - 1] == roots[0]){
            cout << 0 << endl;
            continue;
        }

        for(int i = 0; i < n; i++){
            components[roots[i]].push_back(i);
        }

        int startindx = 0, backindx = 0;
        vector<ll> startcost(n, 1e9), backcost(n, 1e9);
        ll result = 1e18;
        for(int i = 0; i < n; i++){
            while(startindx < components[roots[0]].size()){
                startcost[roots[i]] = startcost[roots[i]] > abs(i - components[roots[0]][startindx]) ? abs(i - components[roots[0]][startindx]) : startcost[roots[i]];
                if(components[roots[0]][startindx] < i){
                    startindx++;
                }
                else{
                    break;
                }
            }
            if(startindx){
                startindx--;
            }
            
            while(backindx < components[roots[n - 1]].size()){
                backcost[roots[i]] = backcost[roots[i]] > abs(i - components[roots[n - 1]][backindx]) ? abs(i - components[roots[n - 1]][backindx]) : backcost[roots[i]];
                if(components[roots[n - 1]][backindx] < i){
                    backindx++;
                }
                else{
                    break;
                }
            }
            if(backindx){
                backindx--;
            }
        }
        for(int i = 0; i < n; i++){
            ll tmp = startcost[i] * startcost[i] + backcost[i] * backcost[i];
            result = tmp < result ? tmp : result;
        }

        cout << result << endl;
    }
}