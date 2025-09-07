#include <iostream>
#include <vector>
#include <unordered_set>
#include <set>
#include <cmath>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
ll U = 4e9;
unordered_set<ll> check;
vector<ll> days;

bool test(ll div){
    if(div > U){
        return 0;
    }
    set<ll> mods;
    for(ll a: days){
        mods.insert(a % div);
        if(mods.size() >= 4){
            return 0;
        }
    }
    return 1;
}

int main(){
    // setIO("cowlender");
    cin >>n;
    for(int i = 0; i < n; i++){
        ll a;
        cin >> a;
        if(a < U){
            U = a;
        }
        if(check.find(a) == check.end()){
            days.push_back(a);
        }
        check.insert(a);
    }
    U /= 4;

    set<ll> divs;
    for(int i = 0; i < 4; i++){
        for(int j = i + 1; j < 4; j++){
            ll diff = abs(days[j] - days[i]);
            for(ll d=1; d < sqrt(diff) + 1; d++){
                if(diff % d == 0){
                    divs.insert(d);
                    divs.insert(diff/d);
                }
            }
        }
    }

    if(days.size() <= 3){
        cout << U * (U + 1) / 2 << endl;
    }
    else{
        ll result = 0;
        for(ll d: divs){
            if(test(d)){
                result += d;
            }
        }
        cout << result << endl;
    }

}