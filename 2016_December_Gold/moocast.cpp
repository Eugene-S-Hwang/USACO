#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

struct Edge{
    int s, e, v;
    bool operator > (const Edge &tmp) const{
        return v > tmp.v;
    }
};

int n;
vector<vector<int>> coords;
vector<int> parents, longest_path, visited;
priority_queue<Edge, vector<Edge>, greater<Edge>> edges;

int root(vector<int> &arr, int i){
    while(arr[i] != i){
        arr[i] = arr[arr[i]];
        i = arr[i];
    }
    return i;
}
bool find(vector<int> &arr, int a, int b){
    if(root(arr, a) == root(arr, b)){
        return 1;
    }
    return 0;
}
void dsunion(vector<int> &arr, int n, int a, int b){
    int roota = root(arr, a);
    int rootb = root(arr, b);

    if(a != b){
        arr[rootb] = roota;
    }
}

int main(){
    setIO("moocast");
    cin >> n;
    parents.resize(n + 1);
    longest_path.resize(n + 1, 0);
    visited.resize(n + 1, 0);

    for(int i = 0; i < n; i++){
        int x, y;
        cin >> x >> y;
        coords.push_back({x, y});
        parents[i + 1] = i + 1;
    }

    for(int i = 0; i < n - 1; i++){
        for(int j = i + 1; j < n; j++){
            edges.push({i, j, (coords[i][0] - coords[j][0])*(coords[i][0] - coords[j][0]) + (coords[i][1] - coords[j][1])*(coords[i][1] - coords[j][1])});
        }
    }

    int edge_num = 0;
    int result = 0;

    while(edge_num < n - 1){
        Edge now = edges.top();
        edges.pop();

        if(!find(parents, now.s, now.e)){
            dsunion(parents, n, now.s, now.e);
            edge_num++;
            result = now.v > result ? now.v : result;
        }
    }

    cout << result << endl;
}