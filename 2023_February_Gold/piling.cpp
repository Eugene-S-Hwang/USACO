#include <iostream>
#include <vector>
#include <climits>
#include <set>
#include <algorithm>
#include <map>
#include <cmath>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

const ll mod = 1e9 + 7; //998244353;

vector<vector<ll>> solve(vector<char> d, string limit){
    vector<vector<ll>> res(d.size() + 1, vector<ll>(d.size() + 1, 0));
    for(int i = 0; i < d.size(); i++){
        vector<vector<vector<ll>>> dp(limit.size() + 1, vector<vector<ll>>(limit.size() + 1, vector<ll>(3, 0)));
        for(int j = i; j < d.size(); j++){
            for(int a = 0; a < limit.size(); a++){
                for(int b = limit.size() - 1; b > a; b--){
                    if(a != limit.size() - 1){
                        if (d[j] > limit[a]) {
                            for (int c = 0; c <= 2; c++) {
                                dp[a][b][2] += dp[a + 1][b][c];
                            }
                        }
                        else if (d[j] == limit[a]) {
                            for (int c = 0; c <= 2; c++) {
                                dp[a][b][c] += dp[a + 1][b][c];
                            }
                        }
                        else {
                            for (int c = 0; c <= 2; c++) {
                                dp[a][b][0] += dp[a + 1][b][c];
                            }
                        }
                    }

                    dp[a][b][2] += dp[a][b - 1][2];
                    if (d[j] > limit[b]) {
                        dp[a][b][2] += dp[a][b - 1][1];
                    }
                    else if (d[j] == limit[b]) {
                        dp[a][b][1] += dp[a][b - 1][1];
                    }
                    else {
                        dp[a][b][0] += dp[a][b - 1][1];
                    }
                    dp[a][b][0] += dp[a][b - 1][0];

                    for (int c = 0; c <= 2; c++) {
                        dp[a][b][c] %= mod;
                    }
                }
            }
            
            for(int a= 0; a < limit.size(); a++){
                int c;
                if(d[j] > limit[a]){
                    c = 2;
                }
                else if(d[j] == limit[a]){
                    c = 1;
                }
                else{
                    c = 0;
                }
                dp[a][a][c] += 2;
            }
            
            for (int a = 0; a < limit.size(); a++) {
                res[i][j] += dp[a][limit.size() - 1][0];
                res[i][j] += dp[a][limit.size() - 1][1];
                if (a != 0) {
                    res[i][j] += dp[a][limit.size() - 1][2];
                }
                res[i][j] %= mod;
            }
        }
    }
    
    return res;
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("piling");
    int n;
    cin >> n;
    ll a, b;
    cin >> a >> b;

    vector<char> d(n);
    for(int i = 0; i < n; i++){
        cin >> d[i];
    }

    vector<vector<ll>> ansleft, ansright;

    string sa = to_string(a - 1), sb = to_string(b);

    ansleft = solve(d, sa);
    ansright = solve(d, sb);

    int q;
    cin >> q;
    for(int i = 0; i < q; i++){
        int a, b;
        cin >> a >> b;
        a--;
        b--;

        cout << (ansright[a][b] - ansleft[a][b] + mod) % mod << '\n';
    }
}