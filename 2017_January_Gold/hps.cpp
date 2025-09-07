#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("hps");
    int n, k;
    cin >> n >> k;

    vector<vector<vector<int>>> dp(k + 1, vector<vector<int>>(n, vector<int>(3, 0)));

    vector<int> hps;
    for(int i = 0; i < n; i++){
        char c;
        cin >> c;
        if(c == 'H'){
            hps.push_back(0);
        }
        else if(c == 'P'){
            hps.push_back(1);
        }
        else{
            hps.push_back(2);
        }
    }
    for(int i = 0; i < 3; i++){
        for(int j = 0 ; j < n; j++){
            int add = hps[j] == i;
            if(j == 0){
                dp[0][j][i] = add;
            }
            else{
                dp[0][j][i] = max(dp[0][j][i], dp[0][j - 1][i] + add);
            }
        }
    }

    int result = max(max(dp[0][n - 1][0], dp[0][n - 1][1]), dp[0][n - 1][2]);
    for(int i = 1; i <= k; i++){
        for(int j = 1; j < n; j++){
            for(int b = 0; b < 3; b++){
                int add = b == hps[j];
                if(b == 0){
                    dp[i][j][b] = max(max(dp[i][j][b], dp[i][j - 1][b] + add), max(dp[i - 1][j - 1][1], dp[i - 1][j - 1][2]) + add);
                }
                else if(b == 1){
                    dp[i][j][b] = max(max(dp[i][j][b], dp[i][j - 1][b] + add), max(dp[i - 1][j - 1][0], dp[i - 1][j - 1][2]) + add);
                }
                else{
                    dp[i][j][b] = max(max(dp[i][j][b], dp[i][j - 1][b] + add), max(dp[i - 1][j - 1][0], dp[i - 1][j - 1][1]) + add);
                }
            }
        }
        result = max(max(dp[i][n - 1][0], dp[i][n - 1][1]), dp[i][n - 1][2]);
    }

    cout << result << endl;
}