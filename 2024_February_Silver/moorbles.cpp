#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
typedef pair<ll, ll> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}



int main(){
    setIO("moorbles");

    int t;
    cin >> t;
    for(int _ = 0; _ < t; _++){
        
        ll n, m, k;
        cin >> n >> m >> k;

        vector<pii> evens, odds;
        for(int i = 0; i < m; i++){
            ll e_max = 0, o_max = 0, e_min = 1001, o_min = 1001;
            for(int j = 0; j < k; j++){
                ll a;
                cin >> a;
                if(a % 2 == 0){
                    e_max = a > e_max ? a : e_max;
                    e_min = a < e_min ? a : e_min;
                }
                else{
                    o_max = a > o_max ? a : o_max;
                    o_min = a < o_min ? a : o_min;
                }
            }
            if(e_min == 1001){
                e_min = 0;
            }
            if(o_min == 1001){
                o_min = 0;
            }
            evens.push_back({e_min, e_max});
            odds.push_back({o_min, o_max});
        }

        vector<ll> psmin(m + 1, 0), psmax(m + 1, 0);
        for(int i = m - 1; i >= 0; i--){
            ll tmp1 = -evens[i].second;
            ll tmp2 = -odds[i].second;
            if(odds[i].second == 0){
                tmp2 = evens[i].first;
            }
            if(evens[i].second == 0){
                tmp1 = odds[i].first;
            }
            ll add = tmp1 < tmp2 ? tmp1: tmp2;
            psmin[i] = psmin[i + 1]+ add;

            tmp1 = -evens[i].second;
            tmp2 = -odds[i].second;
            if(odds[i].second == 0){
                tmp2 = evens[i].first;
            }
            if(evens[i].second == 0){
                tmp1 = odds[i].first;
            }
            add = tmp1 > tmp2 ? tmp1: tmp2;
            psmax[i] = psmax[i + 1] + add;
        }

        vector<string> result;
        ll prevn = n;
        bool stop = 0;
        for(int i = 0; i < m; i++){

            n -= odds[i].second;
            if(odds[i].second == 0){
                n += evens[i].first;
            }
            
            if(n > 0 && (n + psmin[i + 1] > 0 || n + psmax[i + 1] > 0)){
                prevn = n;
                result.push_back("Even");
                continue;
            }

            n = prevn;
            n -= evens[i].second;
            if(evens[i].second == 0){
                n += odds[i].first;
            }

            if(n > 0 && (n + psmin[i + 1] > 0 || n + psmax[i + 1] > 0)){
                prevn = n;
                result.push_back("Odd");
                continue;
            }

            stop = 1;
            break;
        }
        
        if(stop){
            cout << -1 << endl;
        }
        else{
            for(int i = 0; i < m; i++){
                cout << result[i];
                if(i != m - 1){
                    cout << " ";
                }
            }
            cout << endl;
        }
    }
}