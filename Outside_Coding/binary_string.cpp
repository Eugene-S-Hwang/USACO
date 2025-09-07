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


const ll mod = 998244353; //1e9 + 7;

vector<pii> tm;
vector<int> zindx;

bool solve(int m){
    for(int i = 0; i < zindx.size() - m - 1; i++){
        if(m >= tm[zindx[i]].first + tm[zindx[i + m + 1]].second){
            return 1;
        }
    }
    if(m >= tm[zindx[zindx.size() - 1 -m]].first){
        return 1;
    }
    if(m >= tm[zindx[m]].second){
        return 1;
    }
    return 0;
}

int main(){
	ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    setIO("test");
    int t;
    cin >> t;
    
    while(t--){
        string s;
        cin >> s;
        
        tm.resize(s.size());
        int ocount = 0;
        for(int i = 0; i < s.size(); i++){
            if(s[i] == '0'){
                zindx.push_back(i);
                tm[i].first = ocount;
            }
            else{
                ocount++;
            }
        }
        
        ocount = 0;
        for(int i = s.size() - 1; i >= 0; i--){
            if(s[i] == '0'){
                tm[i].second = ocount;
            }
            else{
                ocount++;
            }
        }
        
        int l = 0, r = zindx.size();
        while(l < r){
            int mid = l + (r - l) / 2;
            if(!solve(mid)) { 
                l = mid + 1;
            }
            else{ 
                r = mid;
            }

        }
        
        cout << l << '\n';
    }
}