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

ll n, w;
vector<pii> cows;

bool does(ll x){
    vector<ll> dp(w + 1, INT_MIN);

    dp[0] = 0;
    for(int i = 0; i < n; i++){
        ll weight = cows[i].first;
        ll score = 1000 * cows[i].second - x * cows[i].first;

        for(int j = w; j >= 0; j--){
            int nw = min(w, j + weight);
            if(dp[j] != INT_MIN){
                dp[nw] = max(dp[nw], dp[j] + score);
            }
        }
    }

    return dp[w] >= 0;
}

int main(){
    setIO("talent");

    cin >> n >> w;

    cows.resize(n);
    for(int i = 0; i < n; i++){
        cin >> cows[i].first >> cows[i].second;
    }

    ll left = 0, right = 1000*250*1000 + 1;
    while(left < right){
        int mid = left + ((right - left) +1) / 2;
        if(does(mid)){
            left = mid;
        }
        else{
            right= mid-1;
        }
    }
    cout << right << endl;

}