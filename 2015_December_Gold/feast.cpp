#include <iostream>
#include <vector>
#include <climits>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

// const ll mod = 998244353;

int mx = 0;
int t, a, b;

vector<int> visited(5000001, 0);

void dfs(int indx, bool w){
    visited[indx] = 1;
    mx = max(indx, mx);
    
    if(!visited[indx + a] && indx + a <= t){
        dfs(indx + a, w);
    }
    if(!visited[indx + b] && indx + b <= t){
        dfs(indx + b, w);
    }
    if(w == 0 && !visited[indx/2]){
        dfs(indx/2, 1);
    }
}

int main(){
    setIO("feast");
    cin >> t >> a >> b;

    dfs(0, 0);
    cout << mx << endl;
}