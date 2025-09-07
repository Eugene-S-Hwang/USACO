// https://cses.fi/107/submit/B
// https://usaco.guide/problems/baltic-oi-2009candy/solution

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

bool sortbyst(const vector<int> &a, const vector<int> &b){
    if(a[1] - a[2] == b[1] - b[2]){
        return a[1] + a[2] > b[1] + b[2];
    }
    return a[1] - a[2] < b[1] - b[2];
}

const ll mod = 998244353; //1e9 + 7;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("test");

    int n;
    cin >> n;

    vector<vector<int>> candy(n, vector<int>(3));
    for(int i = 0; i < n; i++){
        candy[i][0] = i;
        cin >> candy[i][1] >> candy[i][2];
    }
    sort(candy.begin(), candy.end(), sortbyst);

    vector<vector<int>> dp;
    for(int i = 0; i < n; i++){
        int left = 0, right = dp.size();
        while(left < right){
            int mid = left + (right - left) / 2;
            if(dp[mid][1] + dp[mid][2] < candy[i][1] + candy[i][2]){ 
                left = mid + 1;
            }
            else { 
                right = mid;
            }
        }

        if(left == dp.size()){
            dp.push_back(candy[i]);
            candy[i].push_back(left + 1);
        }
        else{
            dp[left] = candy[i];
            candy[i].push_back(left + 1);
        }
    }
    
    cout << dp.size() << '\n'; 
    sort(candy.begin(), candy.end());

    for(int i = 0; i < n; i++){
        cout << candy[i][1] << ' ' << candy[i][2] << ' ' << candy[i][3] << '\n';
    }

}