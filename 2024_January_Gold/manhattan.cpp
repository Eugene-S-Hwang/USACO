#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>

using namespace std;
typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("manhattan");
    int n, q;
    cin >> n >> q;

    map<int, int> h, v;
    vector<int> ohlst, ehlst, ovlst, evlst;
    int prevh = -1, prevv = -1;
    for(int i = 0; i < n; i++){
        char dir;
        int c;
        cin >> dir >> c;

        if(dir == 'H'){
            if(c % 2 == 0){
                ehlst.push_back(c);
            }
            else{
                ohlst.push_back(c);
            }
            h[c] = 1;
        }
        else{
            if(c % 2 == 0){
                evlst.push_back(c);
            }
            else{
                ovlst.push_back(c);
            }
            v[c] = 1;
        }
    }
    sort(ehlst.begin(), ehlst.end());
    sort(evlst.begin(), evlst.end());
    sort(ohlst.begin(), ohlst.end());
    sort(ovlst.begin(), ovlst.end());

    // for(int c: hlst){
    //     if(prevh == -1 || c - prevh % 2 == 0){
    //         hlst[c] = 1;
    //     }
    //     else{
    //         hlst[c] = -1;
    //     }
    //     prevh = c;
    // }
    // for(int c: vlst){
    //     if(prevv == -1 || c - prevv % 2 == 0){
    //         vlst[c] = 1;
    //     }
    //     else{
    //         vlst[c] = -1;
    //     }
    //     prevv = c;
    // }

    for(int i = 0; i < q; i++){
        int x, y, d;
        cin >> x >> y >> d;

        char dir;
        int p = 0;
        if(v[x]){
            dir = 'v';
            vector<int>::iterator elow, olow;
            elow = lower_bound(ehlst.begin(), ehlst.end(), y);
            olow = lower_bound(ohlst.begin(), ohlst.end(), y);
            if((elow == ehlst.end() && olow != ohlst.end()) || (olow != ohlst.end() && ohlst[olow - ohlst.begin()] < ehlst[elow - ehlst.begin()])){
                p += ohlst[olow - ohlst.begin()] - y;
                if(ohlst[olow - ohlst.begin()] - y >= d){
                    y += d;
                }
                else{
                    y = ohlst[olow - ohlst.begin()];
                }
            }
            else if((elow != ehlst.end() && olow == ohlst.end()) || (elow != ehlst.end() && ohlst[olow - ohlst.begin()] > ehlst[elow - ehlst.begin()])){
                p += ehlst[elow - ehlst.begin()] - y;
                if(ehlst[elow - ehlst.begin()] - y >= d){
                    y += d;
                }
                else{
                    y = ehlst[elow - ehlst.begin()];
                }
            }
            else{
                y += d;
                p = d;
            }
        }
        else{
            dir = 'h';
            vector<int>::iterator elow, olow;
            elow = lower_bound(evlst.begin(), evlst.end(), x);
            olow = lower_bound(ovlst.begin(), ovlst.end(), x);
            if((elow == evlst.end() && olow != ovlst.end()) || ovlst[olow - ovlst.begin()] < evlst[elow - evlst.begin()]){
                p += ovlst[olow - ovlst.begin()] - x;
                if(ovlst[olow - ovlst.begin()] - x >= d){
                    x += d;
                }
                else{
                    x = ovlst[olow - ovlst.begin()];
                }
            }
            else if((elow != evlst.end() && olow == ovlst.end()) || ovlst[olow - ovlst.begin()] > evlst[elow - evlst.begin()]){
                p += evlst[elow - evlst.begin()] - x;
                if(evlst[elow - evlst.begin()] - x >= d){
                    x += d;
                }
                else{
                    x = evlst[elow - evlst.begin()];
                }
                
            }
            else{
                x += d;
                p = d;
            }
        }

        while(p < d){
            if(p % 2 == 0 && y % 2 == 0){
                vector<int>::iterator nxt = upper_bound(ohlst.begin(), ohlst.end(), y);
                if(nxt != ohlst.end()){
                    int nt = ohlst[nxt - ohlst.begin()];
                    int prevp = p;
                    p += nt - y;
                    if(nt - y >= d - prevp){
                        y += d - prevp;
                    }
                    else{
                        y = nt;
                    }
                }
                else{
                    y += d - p;
                    p = d;
                }
            }
            else if(p % 2 == 0 && y % 2 != 0){
                vector<int>::iterator nxt = upper_bound(ehlst.begin(), ehlst.end(), y);
                if(nxt != ehlst.end()){
                    int nt = ehlst[nxt - ehlst.begin()];
                    int prevp = p;
                    p += nt - y;
                    if(nt - y >= d - prevp){
                        y += d - prevp;
                    }
                    else{
                        y = nt;
                    }
                }
                else{
                    y += d - p;
                    p = d;
                }
            }
            else if(p % 2 != 0 && x % 2 == 0){
                vector<int>::iterator nxt = upper_bound(ovlst.begin(), ovlst.end(), x);
                if(nxt != ovlst.end()){
                    int nt = ovlst[nxt - ovlst.begin()];
                    int prevp = p;
                    p += nt - x;
                    if(nt - x >= d - prevp){
                        x += d - prevp;
                    }
                    else{
                        x = nt;
                    }
                }
                else{
                    x += d - p;
                    p = d;
                }
            }
            else if(p % 2 != 0 && x % 2 != 0){
                vector<int>::iterator nxt = upper_bound(evlst.begin(), evlst.end(), x);
                if(nxt != evlst.end()){
                    int nt = evlst[nxt - evlst.begin()];
                    int prevp = p;
                    p += nt - x;
                    if(nt - x >= d - prevp){
                        x += d - prevp;
                    }
                    else{
                        x = nt;
                    }
                }
                else{
                    x += d - p;
                    p = d;
                }
            }
        }

        cout << x << " " << y << '\n';
    }
}