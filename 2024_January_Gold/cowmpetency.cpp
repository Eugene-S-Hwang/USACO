#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>

using namespace std;
typedef pair<int, int> pii;
typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

const int mod = 1e9 + 7;

int main(){
    setIO("cowmpetency");
    int n, q, c;
    cin >> n >> q >> c;

    vector<pii> pairs;
    vector<int> mults(c + 1, 0);
    map<int, int, greater<int>> tops;
    for(int i = 0; i < q; i++){
        int a, h;
        cin >> a >> h;
        pairs.push_back({a, h});
    }
    sort(pairs.begin(), pairs.end());
    mults[c] = n;

    ll result = 0;
    int prevend = 0;
    for(int i = 0; i < q; i++){
        int end = pairs[i].first, top = pairs[i].second;
        vector<int> mults(c + 1, 0);
        map<int, int>::iterator it = tops.begin();
        while(it != tops.end()){
            int t = it->first;
            if(it->first <= end){
                break;
            }
            mults[it->second]++;
        }

        
    }
}