#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

const int mod = 1e9 + 7;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("test");
    int n;
    cin >> n;

    vector<ll> dp(n + 1);
    dp[0] = 0;
    for(int i = 1; i < n + 1; i++){
        for(int j = 1; j <= 6; j++){
            int ni = i - j;
            if(i == j){
                dp[i]++;
            }
            else if(j < i){
                dp[i] += dp[ni];
            }
        }
        dp[i] %= mod;
    }

    cout << dp[n] << endl;
}