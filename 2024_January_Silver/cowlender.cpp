#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

// bool sortbysec(const vector<int> &a, const vector<int> &b){
//     if(a[0] == b[0]){
//         return a[1] > b[1];
//     }
//     return (a[0] > b[0]);
// }

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef long long ll;

set<ll> days;


int main(){
    // setIO("cowlender");
    int n;
    cin >> n;
    ll mn = 4e9;

    for(int i = 0; i < n; i++){
        ll d;
        cin >> d;
        days.insert(d);
        if(d < mn){
            mn = d;
        }
    }

    ll result = 6;
    if(days.size() <= 3){
        result = (mn/4) * (mn/4 + 1) /2;
    }
    else{
        set<ll>::iterator itr;
        for(ll i = 4; i <= mn/4; i++){
            set<ll> mods;
            for(itr = days.begin(); itr != days.end(); itr++){
                mods.insert(*itr % i);
                if(mods.size() > 3){
                    result -= i;
                    break;
                }
            }
            result += i;
        }
    }

    cout << result << endl;

    return 0;
}