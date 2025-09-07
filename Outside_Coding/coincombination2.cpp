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

const ll mod = 1e9 + 7;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	// setIO("test");

    int n, x;
    cin >> n >> x;

    vector<ll> coins(n);
    vector<ll> dp(x + 1, 0);
    for(int i = 0; i < n; i++){
        cin >> coins[i];
    }
    sort(coins.begin(), coins.end());

    dp[0] = 1;
    for(int i = 0; i < n; i++){
        for(int j = 1; j <= x; j++){
            if(j >= coins[i]){
                dp[j] += dp[j - coins[i]];
                dp[j] %= mod;
            }
        }
    }

    cout << dp[x] << '\n';

}