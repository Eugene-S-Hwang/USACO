#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef long long ll;

int n;
vector<vector<ll>> cows;
int tmp = 0;

void dfs(int c, vector<int> &visited){
    visited[c] = 1;
    tmp++;
    for(int i = 0; i < n; i++){
        if(i != c && !visited[i]){
            ll d = (cows[i][0] - cows[c][0]) * (cows[i][0] - cows[c][0]) + (cows[i][1] - cows[c][1]) * (cows[i][1] - cows[c][1]);
            if(d < cows[c][2] * cows[c][2]){
                dfs(i, visited);
            }
        }
    }
}

int main(){
    setIO("moocast");
    cin >> n;
    for(int i = 0; i < n; i++){
        int x, y, p;
        cin >> x >> y >> p;
        cows.push_back({x, y, p});
    }

    int result = 0;
    for(int i = 0; i < n; i++){
        vector<int> visited(n, 0);
        dfs(i, visited);
        result = tmp > result ? tmp : result;
        tmp = 0;
    }

    cout << result << endl;
}