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

bool sortbyfirst(const vector<int> &a, const vector<int> &b){
    return (a[0] < b[0]);
}

const ll mod = 1e9 + 7; //998244353;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    setIO("radio");
    int n, m;
    cin >> n >> m;

    int fx, fy, bx, by;
    cin >> fx >> fy >> bx >> by;

    string f, b;
    cin >> f >> b;

    vector<vector<int>> dp(n + 1, vector<int>(m + 1, INT_MAX));
    dp[0][0] = 0;

    vector<vector<int>> fcoords, bcoords;
    fcoords.push_back({fx, fy});
    bcoords.push_back({bx, by});
    for(int i = 0; i < n; i++){
        fx -= (int)(f[i] == 'W');
        fx += (int)(f[i] == 'E');
        fy += (int)(f[i] == 'N');
        fy -= (int)(f[i] == 'S');

        fcoords.push_back({fx, fy});
    }

    for(int i = 0; i < m; i++){
        bx -= (int)(b[i] == 'W');
        bx += (int)(b[i] == 'E');
        by += (int)(b[i] == 'N');
        by -= (int)(b[i] == 'S');

        bcoords.push_back({bx, by});
    }

    

    for(int i = 0; i <= n; i++){
        for(int j = 0; j <= m; j++){
            
            if(i < n){
                dp[i + 1][j] = min(dp[i + 1][j], dp[i][j] + (fcoords[i + 1][0] - bcoords[j][0]) * (fcoords[i + 1][0] - bcoords[j][0]) + (fcoords[i + 1][1] - bcoords[j][1]) * (fcoords[i + 1][1] - bcoords[j][1]));
            }

            if(j < m){
                dp[i][j + 1] = min(dp[i][j + 1], dp[i][j] + (fcoords[i][0] - bcoords[j + 1][0]) * (fcoords[i][0] - bcoords[j + 1][0]) + (fcoords[i][1] - bcoords[j + 1][1]) * (fcoords[i][1] - bcoords[j + 1][1]));
            }
            
            if(i < n && j < m){
                dp[i + 1][j + 1] = min(dp[i + 1][j + 1], dp[i][j] + (fcoords[i + 1][0] - bcoords[j + 1][0]) * (fcoords[i + 1][0] - bcoords[j + 1][0]) + (fcoords[i + 1][1] - bcoords[j + 1][1]) * (fcoords[i + 1][1] - bcoords[j + 1][1]));
            }

        }
    }
    
    cout << dp[n][m] << '\n';
}