#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct Edge{
    int s, e, v;
    bool operator > (const Edge &tmp) const{
        return v > tmp.v;
    }
};

vector<int> parent;
int n, m;

int root(vector<int> &arr, int i){
    while(arr[i] != i){
        arr[i] = arr[arr[i]];
        i = arr[i];
    }
    return i;
}
bool find(vector<int> arr, int a, int b){
    if(root(arr, a) == root(arr, b)){
        return 1;
    }
    return 0;
}
void dsunion(vector<int> arr, int n, int a, int b){
    int roota = root(arr, a);
    int rootb = root(arr, b);

    if(a != b){
        parent[rootb] = roota;
    }
}

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("test");

    cin >> n >> m;
    priority_queue<Edge, vector<Edge>, greater<Edge>> pq;
    parent.resize(n + 1);

    for(int i = 0; i <= n; i++){
        parent[i] = i;
    }

    for(int i = 0; i < m; i++){
        int s, e, v;
        cin >> s >> e >> v;
        pq.push({s, e, v});
    }

    int useEdge = 0;
    int result = 0;

    while(useEdge < n - 1){
        Edge now = pq.top();
        pq.pop();

        if(!find(parent, now.s, now.e)){
            dsunion(parent, n, now.s, now.e);
            result += now.v;
            useEdge++;
        }
    }

    cout << result;
}