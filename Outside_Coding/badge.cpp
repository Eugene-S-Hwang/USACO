//https://codeforces.com/contest/1020/problem/B

#include <iostream>
#include <vector>

using namespace std;

int n;
vector<int> ppl, visited, result;
bool incycle = 0;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

void dfs(int start){
    if(result[start] != -2){
        if(result[start] == -1){
            incycle = 1;
            result[start] = start + 1;
        }
        return;
    }
    result[start] = -1;
    dfs(ppl[start]);

    if(result[start] != -1){
        incycle = 0;
    }
    else{
        result[start] = incycle ? start + 1 : result[ppl[start]];
    }
}

int main(){
    setIO("test");
    cin >> n;
    visited.resize(n, 0);
    result.resize(n, -2);
    
    for(int i = 0; i < n; i++){
        int b;
        cin >> b;
        ppl.push_back(--b);
    }

    for(int i = 0; i < n; i++){
        // if(!visited[i]){
        //     vector<int> q;
        //     int a = i;
        //     while(!visited[a]){
        //         visited[a] = 1;
        //         q.push_back(a);
        //         a = ppl[a];
        //     }

        //     if(result[a] == -1){
        //         bool incycle = 0;
        //         for(int j = 0; j < q.size(); j++){
        //             if(q[j] == a){
        //                 incycle = 1;
        //             }
        //             if(incycle){
        //                 result[q[j]] = q[j] + 1;
        //             }
        //             else{
        //                 result[q[j]] = a + 1;
        //             }
        //         }
        //     }   
        //     else{
        //         for(int j = 0; j < q.size(); j++){
        //             result[q[j]] = a + 1;
        //         }
        //     }
        // }
        
        dfs(i);
    }
    
    for(int i = 0; i < n; i++){
        cout << result[i] << " ";
    }
}