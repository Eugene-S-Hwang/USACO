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

ll gcd(ll a, ll b) {
	if (b == 0){
	    return a;
	}
	return gcd(b, a % b);
}

int n, k;
string s1, s2;

vector<int> wpos, gopos;
vector<vector<int>> samemod;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("grass");
    int n;
    cin >> n;

    vector<vector<int>> segs;
    for(int i = 0; i < n; i++){
        int l, r, k;
        cin >> l >> r >> k;
        segs.push_back({l, r, k});
    }

    for(int i = 0; i < n; i++){
        ll cnt = 0;
        for(int j = 0; j < n; j++){
            if(j != i){
                if(segs[i][0] < segs[j][1] && segs[j][1] < segs[i][1]){
                    if(segs[i][0] <= segs[j][0]){
                        cnt += (int)((segs[j][1] - segs[j][0]) >= segs[i][2]);
                    }
                    else{
                        cnt += (int)(segs[j][1] - segs[i][0] >= segs[i][2]);
                    }
                }
                else if(segs[i][0] < segs[j][0] && segs[j][0] < segs[i][1]){
                    cnt += (int)(segs[i][1] - segs[j][0] >= segs[i][2]);
                }
                else if(segs[j][0] <= segs[i][0] && segs[j][1] >= segs[i][1]){
                    cnt += (int)(segs[i][1] - segs[i][0] >= segs[i][2]);
                }
            }
        }

        cout << cnt << '\n';
    }

    return 0;
}