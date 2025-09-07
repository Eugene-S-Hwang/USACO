#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}
int n, m, c;
typedef long long ll;
typedef pair<ll, ll> pii;

vector<int> arr;
vector<vector<int>> paths;
vector<vector<int>> mon;

int main(){
    setIO("time");
    cin >> n >> m >> c;
    
    paths.resize(n);
    mon.resize(1001, vector<int>(n, -1));
    for(int i = 0; i < n; i++){
        int a;
        cin >> a;
        arr.push_back(a);
    }

    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        paths[b].push_back(a);
    }
    mon[0][0] = arr[0];

    int result = arr[0];
    for(int d = 1; d < 1001; d++){
        for(int i = 0; i < n; i++){
            for(int j = 0; j < paths[i].size(); j++){
                if(mon[d - 1][paths[i][j]] != -1){
                    mon[d][i] = max(mon[d][i], mon[d - 1][paths[i][j]] + arr[i] + c *(d - 1) * (d - 1) - c *d * d);
                }
            }
        }
        result = max(mon[d][0], result);
    }
    
    cout << result << endl;
}