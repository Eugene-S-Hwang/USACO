#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n, b, result = 250;
vector<int> spaces;
vector<pii> boots;
vector<vector<int>> visited;

void dfs(int loc, int boot){
    if(visited[loc][boot]){
        return;
    }
    visited[loc][boot] = 1;
    if(loc == n - 1){
        result = boot < result ? boot : result;
        return;
    }
    for(int nloc = loc + 1; nloc <= loc + boots[boot].second; nloc++){
        if(nloc < n && !visited[nloc][boot] && spaces[nloc] <= boots[boot].first){
            dfs(nloc, boot);
        }
    }
    for(int nbt = boot + 1; nbt < b; nbt++){
        if(!visited[loc][nbt] && spaces[loc] <= boots[nbt].first){
            dfs(loc, nbt);
        }
    }
}

int main(){
    setIO("snowboots");
    cin >> n >> b;
    visited.resize(n, vector<int>(b));
    for(int i = 0; i < n; i++){
        int s;
        cin >> s;
        spaces.push_back(s);
    }
    for(int i = 0; i < b; i++){
        int a, b;
        cin >> a >> b;
        boots.push_back({a, b});
    }

    dfs(0, 0);

    cout << result << endl;
}
