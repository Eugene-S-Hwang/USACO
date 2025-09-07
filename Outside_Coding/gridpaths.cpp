#include <iostream>
#include <vector>
#include <climits>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

const ll mod = 1e9 + 7;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("test");
    
    int n;
    cin >> n;

    vector<string> grid(n);
    for(int i = 0; i < n; i++){
        cin >> grid[i];
    }
    
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    dp[0][0] = 1;

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(grid[i][j] == '.'){
                if(i != 0 && grid[i - 1][j] == '.'){
                    dp[i][j] += dp[i - 1][j];
                    dp[i][j] %= mod;
                }
                if(j != 0 && grid[i][j - 1] == '.'){
                    dp[i][j] += dp[i][j - 1];
                    dp[i][j] %= mod;
                }
            }
            else{
                dp[i][j] = 0;
            }
        }
    }

    cout << dp[n - 1][n - 1];
}
