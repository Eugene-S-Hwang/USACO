//https://cses.fi/problemset/task/1093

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

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("test");
    int n;
    cin >> n;
    
    int t = n * (n + 1)/2;
    if(t % 2 == 1){
        cout << 0 << '\n';
        return 0;
    }
    t /= 2;
    vector<vector<ll>> dp(n + 1, vector<ll>(t + 1, 0));
    dp[0][0] = 1;

    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= t; j++){
            dp[i][j] += dp[i - 1][j];
            if(j >= i){
                dp[i][j] += dp[i - 1][j - i];
            }
            dp[i][j] %= mod;
        }
    }

    cout << dp[n][t] << '\n';
}

// for(int i = 1; i <= n * (n + 1)/2; i++){
//         for(int j = 1; j <= n; j++){
//             if(i < m[j]){
//                 break;
//             }
//             dp[i] += dp[i - m[j]] - visited[i-m[j]][m[j]];
//             visited[i][m[j]] += dp[i - m[j]] - visited[i-m[j]][m[j]];
//         }
//     }