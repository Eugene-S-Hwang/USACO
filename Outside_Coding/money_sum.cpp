//https://cses.fi/problemset/task/1745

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

    vector<int> m(n);
    for(int i = 0; i < n; i++){
        cin >> m[i];
    }
    sort(m.begin(), m.end());

    vector<int> dp(100001, 0);
    dp[0] = 1;

    vector<int> result;
    for(int i = 0; i < n; i++){
        for(int j = 100000; j >= 0; j--){
            if(dp[j] == 1){
                if(dp[j + m[i]] != 1){
                    result.push_back(j + m[i]);
                }
                dp[j + m[i]] = 1;
            }
        }
    }

    cout << (int)result.size() << '\n';
    sort(result.begin(), result.end());
    for(int i = 0; i < (int)result.size(); i++){
        cout << result[i] << ' ';
    }
}