//https://cses.fi/problemset/task/1158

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
    int n, x;
    cin >> n >> x;

    vector<pii> books(n);
    for(int i = 0; i < n; i++){
        cin >> books[i].first;
    }
    for(int i = 0; i < n; i++){
        cin >> books[i].second;
    }

    vector<int> dp(x + 1, -1);
    dp[0] = 0;
    int result = 0;
    for(int i = 0; i < n; i++){
        for(int j = x; j >= 0; j--){
            if(dp[j] != -1 && j + books[i].first <= x){
                dp[j + books[i].first] = max(dp[j + books[i].first], dp[j] + books[i].second);
                result = max(dp[j + books[i].first], result);
            }
        }
    }

    cout << result << '\n';
}