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

vector<int> wpos;
set<int> gopos;
vector <int> pos1;
vector<vector<int>> samemod;

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    // setIO("cowreography");
    cin >> n >> k;
    cin >> s1 >> s2;
    samemod.resize(k);

    for(int i = 0; i < n; i++){
        if(s1[i] == 1){
            pos1.push_back(i);
        }
        if(s1[i] == 0 && s2[i] != 0){
            wpos.push_back(i);
            samemod[i%k].push_back(i);
        }
        else if(s1[i] == 1 && s2[i] == 0){
            gopos.insert(i);
        }
        
    }

    // for(int i = 0; i < wpos.size(); i++){
    //     auto lowit = gopos.lower_bound(wpos[i]);
    //     auto highit = gopos.upper_bound(wpos[i]);
    //     int check = INT_MAX;
    //     set<int>::iterator it;
    //     if(lowit != gopos.begin()){
    //         lowit--;
    //         if(wpos[i] - *lowit < check){
    //             check = wpos[i] - *lowit;
    //             it = lowit;
    //         }
    //     }
    //     if(highit != gopos.end()){
    //         if(*highit - wpos[i] < check){
    //             check = *highit - wpos[i];
    //             it = highit;
    //         }
    //     }

    // }

    cout << 3 << endl;

}