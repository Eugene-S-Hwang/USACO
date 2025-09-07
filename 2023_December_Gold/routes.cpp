#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

vector<vector<int>> arr;
vector<vector<int>> direct;

int route_to(int l, int r){
    int res = 0;
    for(int i = l; i < r; i++){
        res ^= arr[l][i] * direct[i][r];
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false);
	cin.tie(0);
    // setIO("routes");

    int n;
    cin >> n;
    arr.resize(n, vector<int>(n, 0));
    direct.resize(n, vector<int>(n));
    
    for(int i = 0; i < n - 1; i++){
        string js;
        cin >> js;
        for(int j = i + 1; j < n; j++){
            arr[i][j] = js[j - (i + 1)] - '0';
        }
    }
    
    int result = 0;
    for(int i = n - 1; i >= 0; i--){
        for(int j = i + 1; j < n; j++){
            direct[i][j] = arr[i][j] ^ route_to(i, j); //check if parity is equal
            result += direct[i][j];
        }
    }

    cout << result << '\n';
    
}