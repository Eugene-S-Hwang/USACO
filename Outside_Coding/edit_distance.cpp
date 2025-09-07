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

const ll mod = 1e9 + 7;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    // setIO("test");
    
    string s1, s2;
    cin >> s1 >> s2;
    
    vector<vector<int>> dp(s1.size() + 1, vector<int>(s2.size() + 1, 0));
    for(int i = 0; i <= s2.size(); i++){
        dp[0][i] = i;
    }
    for(int i = 0; i <= s1.size(); i++){
        dp[i][0] = i;
    }
    for(int i = 1; i <= s1.size(); i++){
        for(int j = 1; j <= s2.size(); j++){
            dp[i][j] = min(min(dp[i - 1][j] + 1, dp[i][j - 1] + 1), dp[i - 1][j - 1] + (int)(s1[i - 1] != s2[j - 1]));
        }
    }
    
    cout << dp[s1.size()][s2.size()] << '\n';
}