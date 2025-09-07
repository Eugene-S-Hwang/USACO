// https://cses.fi/problemset/task/1690

#include <iostream>
#include <vector>
#include <climits>
#include <set>
#include <algorithm>
#include <map>
#include <cmath>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

typedef long long ll;
typedef pair<int, int> pii;

const ll mod = 1e9 + 7;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("test");

    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> rts(n);
    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        rts[--b].push_back(--a);
    }

    vector<vector<ll>> dp(1<<n, vector<ll>(n));

    dp[1][0] = 1;
    for(int s = 2; s < 1 << n; s++){
        if((s & (1 << (n - 1))) && s != ((1 << n) - 1)){
            continue;
        }
        if(s & (1 << 0)){
            for(int end = 0; end < n; end++){
                if(s & (1 << end)){
                    int prev = s - (1 << end);
                    for(int e : rts[end]){
                        if(s & (1 << e)){
                            dp[s][end] += dp[prev][e];
                            dp[s][end] %= mod;
                        }
                    }
                }
            }
        }
    }

    cout << dp[(1<<n) - 1][n - 1] << '\n';
}

// using ll = long long;

// const int MAX_N = 20;
// const ll MOD = (ll)1e9 + 7;

// ll dp[1 << 5][5];
// // come_from[i] contains the cities that can fly to i
// vector<int> come_from[5];

// int main() {
//     setIO("test");
// 	int city_num;
// 	int flight_num;
// 	cin >> city_num >> flight_num;
// 	for (int f = 0; f < flight_num; f++) {
// 		int start, end;
// 		cin >> start >> end;
// 		come_from[--end].push_back(--start);
// 	}

// 	dp[1][0] = 1;
// 	for (int s = 2; s < 1 << city_num; s++) {
// 		// only consider subsets that have the first city
// 		if ((s & (1 << 0)) == 0) continue;
// 		// also only consider subsets with the last city if it's the full subset
// 		if ((s & (1 << (city_num - 1))) && s != ((1 << city_num) - 1)) continue;

// 		for (int end = 0; end < city_num; end++) {
// 			if ((s & (1 << end)) == 0) continue;

// 			// the subset that doesn't include the current end
// 			int prev = s - (1 << end);
// 			for (int j : come_from[end]) {
// 				if ((s & (1 << j))) {
// 					dp[s][end] += dp[prev][j];
// 					dp[s][end] %= MOD;
// 				}
// 			}
// 		}
// 	}
// 	cout << dp[(1 << city_num) - 1][city_num - 1] << '\n';
// }