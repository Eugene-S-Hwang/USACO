//https://cses.fi/problemset/task/1682

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

int n, m;
vector<int> visited1, visited2;
vector<vector<int>> flights, backflights;

void dfs1(int c){
    visited1[c] = 1;
    for(int i = 0; i < flights[c].size(); i++){
        if(!visited1[flights[c][i]]){
            dfs1(flights[c][i]);
        }
    }
}
void dfs2(int c){
    visited2[c] = 1;
    for(int i = 0; i < backflights[c].size(); i++){
        if(!visited2[backflights[c][i]]){
            dfs2(backflights[c][i]);
        }
    }
}

int main(){
    // setIO("test");
    cin >> n >> m;
    visited1.resize(n, 0);
    visited2.resize(n, 0);
    flights.resize(n);
    backflights.resize(n);

    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        flights[a].push_back(b);
        backflights[b].push_back(a);
    }

    dfs1(0);
    bool skip = 0;
    for(int i = 0; i < n; i++){
        if(!visited1[i]){
            cout << "NO" << endl;
            cout << 1 << " " << i + 1 << endl;
            skip = 1;
            break;
        }
    }

    if(!skip){
        dfs2(0);
        for(int i = 0; i < n; i++){
            if(!visited2[i]){
                cout << "NO" << endl;
                cout << i + 1 << " " << 1 << endl;
                skip = 1;
                break;
            }
        }
    }
    if(!skip){
        cout << "YES" << endl;
    }
    
}