#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n, k;
vector<ll> edges;
vector<int> visited;

void mst(){
    for(int i = 0; i < n; i++){
        int min_j = -1;
        for(int j = 0; j < n; j++){
            if(!visited[j] && (min_j == -1 || edges[j] < edges[min_j])){
                min_j = j;
            }
        }
        visited[min_j] = 1;

        for(int j = 0; j < n; j++){
            if(!visited[j]){
                edges[j] = min(edges[j], (2019201913ll * min(min_j + 1, j + 1) + 2019201949ll * max(min_j + 1, j + 1))%2019201997ll);
            }
        }
    }
}

int main(){
    setIO("walk");
    cin >> n >> k;
    edges.resize(n, 2019201997);
    visited.resize(n, 0);
    mst();
    sort(edges.begin(), edges.end());
    cout << edges[n - 1 - (k - 1)] << endl;
}