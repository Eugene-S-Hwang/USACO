#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <set>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

ll intercept(ll s, ll x, ll y){
    ll result = y - x * s;
    return result;
}

int main(){
    setIO("target");
    int t;

    cin >> t;

    for(int _ = 0; _ < t; _++){
        int n, x;
        cin >> n >> x;

        vector<vector<ll>> top, bottom, close;
        set<ll, greater<ll>> xs;
        for(int i = 0; i < n; i++){
            ll y1, y2, x2;
            cin >> y1 >> y2 >> x2;

            // coords[x2].push_back({y2, 1});
            // coords[x2].push_back({y1, 0});
            // coords[x].push_back({y2, 1});
            // coords[x].push_back({y1, 0});
            top.push_back({x2, y2});
            bottom.push_back({x2, y1});
            close.push_back({x, y2});
            close.push_back({x, y1});
            xs.insert(x2);
        }
        xs.insert(x);

        vector<ll> posslope, negslope;
        for(int i = 0; i < 4 * n; i++){
            ll s;
            cin >> s;
            if(s > 0){
                posslope.push_back(s);
            }
            else{
                negslope.push_back(s);
            }
        }
        sort(posslope.begin(), posslope.end());
        sort(negslope.begin(), negslope.end(), greater<ll>());
        sort(close.begin(), close.end(), greater<vector<ll>>());

        ll largey = 4e18, smally = -4e18;

        if(bottom.size() > posslope.size() || top.size() > negslope.size()){
            cout << -1 << endl;
            continue;
        }

        for(int i = 0; i < top.size(); i++){
            for(int j = 0; j < negslope.size(); j++){
                ll y_inter = intercept(negslope[j], top[i][0], top[i][1]);
                largey = y_inter < largey ? y_inter : largey;
            }
        }
        for(int i = 0; i < bottom.size(); i++){
            for(int j = 0; j < posslope.size(); j++){
                ll y_inter = intercept(posslope[j], top[i][0], top[i][1]);
                smally = y_inter > smally ? y_inter : smally;
            }
        }
        int i = 0;
        int pindx = posslope.size() - 1, nindx = negslope.size() - 1;
        for(; i < close.size(); i++){
            if(pindx >= top.size()){
                ll y_inter = intercept(posslope[pindx], close[i][0], close[i][1]);
                largey = y_inter > largey ? y_inter : largey;
                smally = y_inter < smally ? y_inter : smally;
                pindx--;
            }
            else{
                break;
            }
        }
        for(; i < close.size(); i++){
            if(nindx >= bottom.size()){
                ll y_inter = intercept(negslope[nindx], close[i][0], close[i][1]);
                largey = y_inter > largey ? y_inter : largey;
                smally = y_inter < smally ? y_inter : smally;
                nindx--;
            }
            else{
                break;
            }
        }

        cout << largey - smally << endl;
    }
}