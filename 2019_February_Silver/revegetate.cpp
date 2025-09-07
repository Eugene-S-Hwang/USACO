#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef pair<char, int> pci;
typedef long long ll;

int n, m;
int tmp = 1;
vector<vector<pci>> fields;
vector<int> visited;

void dfs(int a, int color){
    if(tmp == 0){
        return;
    }
    for(int i = 0; i < fields[a].size(); i++){
        if(visited[fields[a][i].second] == -1){
            int ncolor = fields[a][i].first == 'S' ? color : !color;
            visited[fields[a][i].second] = ncolor;
            dfs(fields[a][i].second, ncolor);
        }
        else{
            if((fields[a][i].first == 'S' && visited[fields[a][i].second] != color) || (fields[a][i].first == 'D' && visited[fields[a][i].second] == color)){
                tmp = 0;
                return;
            }
        }
    }
}

int main(){
    setIO("revegetate");
    cin >> n >> m;
    fields.resize(n);
    visited.resize(n, -1);

    for(int i = 0; i < m; i++){
        char f;
        int a, b;
        cin >> f >> a >> b;
        a--;
        b--;
        fields[a].push_back({f, b});
        fields[b].push_back({f, a});
    }

    ll result = 0;
    for(int i = 0; i < n; i++){
        if(visited[i] == -1){
            visited[i] = 1;
            dfs(i, 1);
            result++;
            if(tmp == 0){
                result = 0;
                break;
            }
        }
    }

    if(result > 0){
        cout << 1;
        for(int i = 0; i < result; i++){
            cout << 0;
        }
    }
    else{
        cout << 0 << endl;
    }
}