#include <iostream>
#include <vector>
#include <climits>
#include <set>
#include <algorithm>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
	// setIO("test");
	int n, x;
	cin >> n >> x;

	vector<ll> coins(n), dp(x + 1, INT_MAX);
	for(int i = 0; i < n; i++){
		cin >> coins[i];
	}
	sort(coins.begin(), coins.end());
	
	dp[0] = 0;
	for(int i = 1; i <= x; i++){
		for(int j = 0; j < n; j++){
			if(coins[j] > i){
				break;
			}
			dp[i] = min(dp[i - coins[j]] + 1, dp[i]);
		}
	}
	
	if(dp[x] != INT_MAX){
		cout << dp[x] << '\n';
	}
	else{
		cout << -1 << '\n';
	}
}