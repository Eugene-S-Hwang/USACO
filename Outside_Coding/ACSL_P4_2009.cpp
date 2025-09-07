//https://dmoj.ca/problem/acsl1p4

#include <iostream>
#include <vector>

using namespace std;

int v = 0;
int n, k;
vector<vector<int>> games;

void dfs(vector<int> &visited, int p, int start){
    if(p == start && visited[p]){
        v = 1;
        return;
    }
    if(visited[p] || v){
        return;
    }

    visited[p] = 1;
    for(int i = 0; i < games[p].size(); i++){
        dfs(visited, games[p][i], start);
    }
}

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("test");
    cin >> n >> k;
    games.resize(n);

    for(int i = 0; i < k; i++){
        int a, b, sa, sb;
        cin >> a >> b >> sa >> sb;
        a--;
        b--;
        if(sa > sb){
            games[a].push_back(b);
        }
        else{
            games[b].push_back(a);
        }
    }

    int result = 0;
    for(int i = 0; i < n; i++){
        vector<int> visited(n, 0);
        dfs(visited, i, i);
        if(v){
            result++;
        }
        v = 0;
    }

    cout << result << endl;

}