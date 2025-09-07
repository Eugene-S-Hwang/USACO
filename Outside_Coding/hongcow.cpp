#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n, m, k;
int v;
vector<int> govs;
// vector<int> parents;
// vector<int> sz;
vector<int> visited;
vector<vector<int>> e;

// int root(vector<int> &arr, int i){
//     while(arr[i] != i){
//         arr[i] = arr[arr[i]];
//         i = arr[i];
//     }
//     return i;
// }
// bool find(vector<int> &arr, int a, int b){
//     if(root(arr, a) == root(arr, b)){
//         return 1;
//     }
//     return 0;
// }
// void dsunion(vector<int> &arr, int a, int b){
//     int roota = root(arr, a);
//     int rootb = root(arr, b);

//     if(roota != rootb){
//         if(sz[roota] > sz[rootb] || govs[roota]){
//             arr[rootb] = arr[roota];
//             sz[roota] += sz[rootb];
//         }
//         else{
//             arr[roota] = arr[rootb];
//             sz[rootb] += sz[roota]; 
//         }
//     }
    
// }

void dfs(int i){
    v++;
    visited[i] = 1;
    for(int j : e[i]){
        if(!visited[j]){
            dfs(j);
        }
    }
}

int main(){
    // setIO("test");
    cin >> n >> m >> k;
    govs.resize(n + 1, 0);
    visited.resize(n + 1, 0);
    e.resize(n + 1);
    // sz.resize(n + 1, 1);
    
    // for(int i = 0; i <= n; i++){
    //     parents.push_back(i);
    // }

    for(int i = 0; i < k; i++){
        int c;
        cin >> c;
        govs[c] = 1;
    }

    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        e[a].push_back(b);
        e[b].push_back(a);
        // dsunion(parents, a, b);
    }

    int max_gov_connect = 0;
    // for(int i = 1; i <= n; i++){
    //     if(govs[i]){
    //         max_gov_connect = sz[i] > max_gov_connect ? sz[i] : max_gov_connect;
    //     }
    // }

    int result = 0;
    int total_gov_paths = 0;
    for(int i = 1; i <= n; i++){
        // int city = root(parents, i);
        // if(!visited[city]){
        //     if(govs[city]){
        //         result += sz[city] * (sz[city] - 1) / 2;
        //         total_gov_paths += sz[city];
        //     }
        //     // else{
        //     //     result += sz[city] * (sz[city] - 1)  / 2;
        //     //     result += max_gov_connect * sz[city];
        //     //     max_gov_connect += sz[city];
        //     // }
        //     visited[city] = 1;
        // }
        if(!visited[i] && govs[i]){
            v = 0;
            dfs(i);
            max_gov_connect = v > max_gov_connect ? v : max_gov_connect;
            result += v * (v - 1) / 2;
            total_gov_paths += v;
        }
    }
    n -= total_gov_paths;
    n += max_gov_connect;

    cout << result - max_gov_connect * (max_gov_connect - 1) / 2 + n * (n - 1) / 2 - m << endl;
}