//https://cses.fi/problemset/task/1672/

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("test");
    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<ll>> result(n + 1, vector<ll>(n + 1, 1e18));

    for(int i = 0; i < m; i++){
        int a, b;
        ll c;
        cin >> a >> b >> c;

        if(c < result[a][b]){
            result[a][b] = c;
            result[b][a] = c;
        }
    }

    for(int i = 1; i < n + 1; i++){
        result[i][i] = 0;
    }

    for(int k = 1; k < n + 1; k++){
        for(int i = 1; i < n + 1; i++){
            for(int j = 1; j < n + 1; j++){
                if(result[i][k] != 1e18 && result[k][j] != 1e18){
                    result[i][j] = min(result[i][j], result[i][k] + result[k][j]);
                }
            }
        }
    }

    for(int i = 0; i < q; i++){
        int a, b;
        cin >> a >> b;
        if(result[a][b] == 1e18){
            cout << -1 << endl;
        }
        else{
            cout << result[a][b] << endl;
        }
    }
}