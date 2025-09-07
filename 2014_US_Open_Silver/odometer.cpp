#include <iostream>
#include <vector>
#include <climits>
#include <set>
#include <algorithm>
#include <map>
#include <cmath>
 
using namespace std;
 
typedef long long ll;
typedef pair<ll, ll> pii;
 
void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 
 
const ll mod = 998244353; //1e9 + 7;

vector<vector<vector<vector<ll>>>> dp(19, vector<vector<vector<ll>>>(50, vector<vector<ll>>(2, vector<ll>(2, -1))));
string n;

void reset() {
	for (int i = 0; i < 19; i++) {
		for (int j = 0; j < 50; j++) {
			for (int k = 0; k < 2; k++) {
				for (int l = 0; l < 2; l++) { dp[i][j][k][l] = -1; }
			}
		}
	}
}

ll fdp(int p, int k, int under, int started, int targ1, int targ2){
    if(p == n.size()){
        if(!started){
            return 0;
        }
        
        if(targ2 != -1){
            if(k == 20){
                return 1;
            }
            else{
                return 0;
            }
        }

        if(k >= 20){
            return 1;
        }

        return 0;
    }

    if(dp[p][k][under][started] != -1){
        return dp[p][k][under][started];
    }

    ll ans = 0;
    for(int i = 0; i <= 9; i++){
        int c = n[p] - '0';
        if(c < i && !under){
            break;
        }

        bool n_under = under || i < c;

        bool n_started = started || i != 0;

        if(n_started && targ2 != -1 && i != targ1 && i != targ2){
            continue;
        }

        int nk = k;
        if(n_started){
            if(i == targ1){
                nk++;
            }
            else{
                nk--;
            }
        }
        
        ans += fdp(p + 1, nk, n_under, n_started, targ1, targ2);
    }
    dp[p][k][under][started] = ans;

    return dp[p][k][under][started];
}

ll calc(ll num){
    n = to_string(num);

    ll ans = 0;
    for(int i = 0; i <= 9; i++){
        // dp.resize(19, vector<vector<vector<int>>>(50, vector<vector<int>>(2, vector<int>(2, -1))));
        reset();
        ans += fdp(0, 20, 0, 0, i, -1);
    }

    ll repeat = 0;
    for(int i = 0; i <= 9; i++){
        for(int j = 0; j <= 9; j++){
            // dp.resize(19, vector<vector<vector<int>>>(50, vector<vector<int>>(2, vector<int>(2, -1))));
            reset();
            repeat += fdp(0, 20, 0, 0, i, j);
        }
    }

    return ans - (repeat/2);
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    setIO("odometer");
    ll x, y;
    cin >> x >> y;
    cout << calc(y) - calc(x - 1) << '\n';

}