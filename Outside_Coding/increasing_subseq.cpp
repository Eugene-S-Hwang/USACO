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

    vector<int> nums(n);
    for(int i = 0; i < n; i++){
        cin >> nums[i];
    }

    vector<int> dp;
    for(int i = 0; i < n; i++){
        int pos = lower_bound(dp.begin(), dp.end(), nums[i]) - dp.begin();

        if(pos == dp.size()){
            dp.push_back(nums[i]);
        }
        else{
            dp[pos] = nums[i];
        }
    }

    cout << dp.size() << '\n';
}
