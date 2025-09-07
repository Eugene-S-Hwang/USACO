#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("test");
    int n, m; //n = number of nodes, m = number of paths
    cin >> n >> m;

    vector<vector<int>> a(n + 1); //a collection of paths
    vector<int> numberofin(n + 1); //amt of times this node is entered

    for(int i =0; i < m; i++){
        int s, e;
        cin >> s >> e;
        a[s].push_back(e);
        numberofin[e]++;
    }

    queue<int> q;

    for(int i = 1; i <= n; i++){
        if(numberofin[i] == 0){
            q.push(i); //find all nodes that are not entered into --> the starting nodes of the graph
        }
    }

    while(!q.empty()){
        int node = q.front();
        q.pop();
        cout << node << " ";
        for(int next : a[node]){
            numberofin[next]--;
            if(numberofin[next] == 0){
                q.push(next); //once the node has no more other entering points, it is added to the queue
            }
        }
    }
}