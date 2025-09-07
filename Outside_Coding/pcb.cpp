// https://cses.fi/105/submit/C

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

const ll mod = 998244353; //1e9 + 7;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("test");
    
    int n;
    cin >> n;

    vector<pii> cs(n);
    for(int i = 0; i < n; i++){
        cin >> cs[i].first >> cs[i].second;
    }
    sort(cs.begin(), cs.end());

    vector<int> dp;
    dp.push_back(-1);
    for(int i = 0; i < n; i++){
        int left = 0, right = dp.size() - 1;
        while(left < right){
            int mid = left + (right - left) / 2;
            if(dp[mid] > cs[i].second) { 
                left = mid + 1;
            }
            else { 
                right = mid;
            }
        }

        if(dp[left] > cs[i].second){
            dp.push_back(cs[i].second);
        }
        else{
            dp[left] = cs[i].second;
        }
    }

    cout << dp.size() << '\n';
}