//Lowest common ancestor

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

static int n, kmax;
static vector<vector<int>> tree;
static vector<int> depth;
static int ancestors[21][100001];

void bfs(int indx){
    queue<int> q;
    q.push(indx);

    int count = 0, nowsize = 1, level = 1;
    vector<int> visited(n + 1, 0);
    visited[q.front()] = 1;
    while(!q.empty()){
        int node = q.front();
        q.pop();

        for(int next: tree[node]){
            if(!visited[next]){
                ancestors[0][next] = node;
                q.push(next);
                visited[next] = 1;
                depth[next] = level;
            }
        }
        count++;
        if(nowsize == count){
            count = 0;
            nowsize = q.size();
            level++;
        }
    }
}

int lca(int a, int b){
    if(depth[a] < depth[b]){
        int tmp = b;
        b=a;
        a = tmp;
    }

    for(int i = kmax; i >= 0; i--){
        if(pow(2, i) <= depth[a] - depth[b]){
            if(depth[b] <= depth[ancestors[i][a]]){
                a = ancestors[i][a];
            }
        }
    }

    for(int i = kmax; i >= 0 && a != b; i--){
        if(ancestors[i][a] != ancestors[i][b]){
            a = ancestors[i][a];
            b = ancestors[i][b];
        }
    }

    if(a != b){
        a = ancestors[0][a];
    }

    return a;
}

int main(){
    // setIO("test");
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n;
    
    tree.resize(n + 1);
    for(int i = 0; i < n - 1; i++){
        int a, b;
        cin >> a >> b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }

    depth.resize(n + 1, 0);
    
    int max2k = 1;
    kmax = 0;
    while(max2k <= n){
        max2k <<= 2;
        kmax++;
    }

    // ancestors.resize(cnt, vector<int>(n + 1, 0)); //each row is the 2^kth ancestor of the node i

    depth[1] = 0;
    bfs(1);

    for(int i = 1; i <= kmax; i++){
        for(int j =1; j <= n; j++){
            ancestors[i][j] = ancestors[i - 1][ancestors[i - 1][j]];
        }
    }

    int m;
    cin >> m;
    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;

        cout << lca(a, b);
        if(i != m - 1){
            cout << "\n";
        }
    }

    return 0;
}