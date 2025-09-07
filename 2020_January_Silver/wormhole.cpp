#include <iostream>
// #include <fstream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n, m;
vector<int> cows;
vector<vector<vector<int>>> holes;

void dfs(vector<int> &visited, int start, int k, int group){
    visited[start] = group;
    for(int i = 0; i < holes[start].size(); i++){
        if(visited[holes[start][i][0]] == -1 && holes[start][i][1] >= k){
            dfs(visited, holes[start][i][0], k, group);
        }
    }
}

bool binarysearch(int k){
    vector<int> visited(n, -1);
    for(int i = 0; i < n; i++){
        if(visited[i] == -1){
            dfs(visited, i, k, i);
        }
    }
    
    for(int i = 0; i < n; i++){
        if(visited[cows[i]] != visited[i]){
            return 1;
        }
    }
    return 0;
}

int main(){
    setIO("wormsort");
    cin >> n >> m;
    holes.resize(n);
    
    bool stop = 1;
    for(int i = 0; i < n; i++){
        int c;
        cin >> c;
        cows.push_back(c - 1);
        if(c - 1 != i){
            stop = 0;
        }
    }
    if(stop){
        cout << -1 << endl;
    }
    else{
        int mx = 0;
        for(int i = 0; i < m; i++){
            int a, b, c;
            cin >> a >> b >> c;
            a--;
            b--;
            holes[a].push_back({b, c});
            holes[b].push_back({a, c});
            mx = c > mx ? c : mx;
        }

        int left = 1, right = mx;
        while(left < right){
            // Prevent (left + right) overflow
            int mid = left + (right - left) / 2;
            // or 
            // int mid = (int)(((long)j+i)/2);
            if(!binarysearch(mid)){ 
                left = mid + 1;
            }
            else { 
                right = mid;
            }
        }

        cout << left - 1 << endl;
    }
    


    return 0;
}