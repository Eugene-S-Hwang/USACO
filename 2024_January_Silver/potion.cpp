#include <iostream>
#include <vector>

using namespace std;

int n;
int tmp = 0;
vector<int> pots;
vector<int> children;
vector<int> leaves;
vector<vector<int>> edges;
vector<int> visited;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

void dfs(int indx){
    if(tmp != 0){
        return;
    }
    if(!visited[indx] && leaves[indx]){
        tmp = 1;
        visited[indx] = 1;
        return;
    }
    for(int i = 0; i < edges[indx].size(); i++){
        if(tmp != 0){
            return;
        }
        dfs(edges[indx][i]);
    }
}

int main(){
    // setIO("potion");
    cin >> n;

    children.resize(n + 1, 0);
    edges.resize(n + 1);
    leaves.resize(n+ 1, 1);
    visited.resize(n + 1, 0);
    for(int i=  0 ;i < n; i++){
        int p;
        cin >> p;
        pots.push_back(p);
    }

    for(int i = 0; i < n - 1; i++){
        int a, b;
        cin >> a >> b;
        edges[a].push_back(b);
        leaves[a] = 0;
        children[a]++;
    }
    
    int min_trav = 0;
    for(int i = 1 ; i <= n; i++){
        if(leaves[i]){
            children[i]++;
            min_trav++;
        }
    }

    int result = 0;
    for(int i = 0; i < min_trav; i++){
        int p = pots[i];
        dfs(p);
        result += tmp;
        tmp = 0;
    }

    cout << result << endl;

}