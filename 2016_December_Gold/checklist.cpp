#include <iostream>
#include <vector>
#include <climits>
#include <set>
#include <algorithm>
#include <map>
#include <cmath>

using namespace std;

typedef long long ll;
typedef pair<ll, ll> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

const ll mod = 998244353; //1e9 + 7;

ll dfind(pii a, pii b){
    return (a.first - b.first) * (a.first - b.first) + (a.second - b.second) * (a.second - b.second);
}

int main(){
    setIO("checklist");

    int h, g;
    cin >> h >> g;
    vector<vector<pii>> cows(2);
    cows[0].resize(h + 1);
    cows[1].resize(g + 1);
    vector<vector<ll>> dph(h + 1, vector<ll>(g + 1, INT_MAX));
    vector<vector<ll>> dpg(h + 1, vector<ll>(g + 1, INT_MAX));

    for(int i = 1; i <= h; i++){
        cin >> cows[0][i].first >> cows[0][i].second;
    }
    for(int i = 1; i <= g; i++){
        cin >> cows[1][i].first >> cows[1][i].second;
    }

    dph[1][0] = 0;
    for(int i = 1; i <= h; i++){
        for(int j = 0; j <= g; j++){
            if(i != 1){
                dph[i][j] = min(dph[i - 1][j] + dfind(cows[0][i - 1], cows[0][i]), dpg[i - 1][j] + dfind(cows[1][j], cows[0][i]));
            }
            if(j != 0){
                dpg[i][j] = min(dph[i][j - 1] + dfind(cows[0][i], cows[1][j]), dpg[i][j - 1] + dfind(cows[1][j - 1], cows[1][j]));
            }
        }
    }

    cout << dph[h][g] << '\n';
}
