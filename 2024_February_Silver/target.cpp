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
    // setIO("target");
    int t;

    cin >> t;

    for(int _ = 0; _ < t; _++){
        int n, x;
        cin >> n >> x;

        map<ll, vector<vector<ll>>> coords;
        set<ll, greater<ll>> xs;
        for(int i = 0; i < n; i++){
            ll y1, y2, x2;
            cin >> y1 >> y2 >> x2;

            coords[x2].push_back({y2, 1});
            coords[x2].push_back({y1, 0});
            coords[x].push_back({y2, 1});
            coords[x].push_back({y1, 0});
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

        ll largey = 0, smally = 4e18;
        int posindx = 0, negindx = 0, indx = 0;
        bool stop = 0;
        for(auto x2: xs){
            int x_size = coords[x2].size();
            sort(coords[x2].begin(), coords[x2].end(), greater<vector<ll>>());
            
            if(x2 != x){
                int up = 0, down = x_size - 1;
                for(int i = 0; i < x_size; i++){
                    if(coords[x2][up][1] == 1){
                        if(negindx < negslope.size()){
                            ll y_inter = intercept(negslope[negindx], x2, coords[x2][up][0]);
                            largey = y_inter > largey ? y_inter : largey;
                            smally = y_inter < smally ? y_inter : smally;
                            negindx++;
                        }
                        else{
                            stop = 1;
                            break;
                        }
                    }
                    if(coords[x2][down][1] == 0){
                        if(posindx < posslope.size()){
                            ll y_inter = intercept(posslope[posindx], x2, coords[x2][down][0]);
                            largey = y_inter > largey ? y_inter : largey;
                            smally = y_inter < smally ? y_inter : smally;
                            posindx++;
                        }
                        else{
                            stop = 1;
                            break;
                        }
                    }
                    up++;
                    down--;
                }
            }
            else{
                int pindx = posslope.size() - 1, nindx = negslope.size() - 1;
                int i =0;
                for(; i < x_size; i++){
                    if(pindx >= posindx){
                        ll y_inter = intercept(posslope[pindx], x2, coords[x2][i][0]);
                        largey = y_inter > largey ? y_inter : largey;
                        pindx--;
                    }
                    else{
                        break;
                    }
                }
                for(; i < x_size; i++){
                    if(nindx >= negindx){
                        ll y_inter = intercept(negslope[nindx], x2, coords[x2][x_size - i - 1][0]);
                        largey = y_inter > largey ? y_inter : largey;
                        smally = y_inter < smally ? y_inter : smally;
                        nindx--;
                    }
                    else{
                        break;
                    }
                }

            }

            if(stop){
                break;
            }
        }

        if(stop){
            cout << -1 << endl;
            continue;
        }

        cout << largey - smally << endl;
    }
}