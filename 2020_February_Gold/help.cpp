#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

const int MOD = 1e9 + 7;

int main(){
    setIO("help");
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    vector<ll> p2(n + 1, 0);
    p2[0] = 1;
    for(int i = 1; i < n + 1; i++){
        p2[i] = (p2[i - 1] * 2) % MOD;
    }

    vector<vector<int>> pts;
    vector<int> ends(2 * n + 1, 0);
    vector<int> above(n, 0);
    for(int i = 0; i < n; i++){
        int a, b;
        cin >> a >> b;
        pts.push_back({a, i});
        pts.push_back({b, i});
        ends[a] = 1;
        ends[b] = -1;
    }

    sort(pts.begin(), pts.end());

    int cnt = 0;
    for(int i = 0; i < pts.size(); i++){
        int p = pts[i][0];
        if(ends[p] == 1){
            cnt++;
        }
        else{
            above[pts[i][1]] = cnt;
            cnt--;
        }
    }

    ll result = 0;
    for(int i = 0; i < n; i++){
        result = (result + p2[n - above[i]]) % MOD;
    }

    cout << result << '\n';
}
