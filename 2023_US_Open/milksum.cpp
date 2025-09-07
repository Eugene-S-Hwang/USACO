#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef long long ll;

vector<ll> cows, ogcows, sumcows;
unordered_map<ll, int> cowspos;

int main(){
    // setIO("milksum");
    int n;
    cin >> n;

    for(int i = 0; i < n; i++){
        ll a;
        cin >> a;
        cows.push_back(a);
        ogcows.push_back(a);
    }
    sort(cows.begin(), cows.end());

    ll base = 0;
    sumcows.resize(n);
    ll sum = 0;
    for(int i = 0; i < n; i++){
        base += cows[i] * (i + 1);
        cowspos[cows[i]] = i;
        sum += cows[i];
        sumcows[i] = sum;
    }

    int q;
    cin >> q;
    for(int _ = 0; _ < q; _++){
        ll indx, j;
        cin >> indx >> j;
        
        ll val = base;
        vector<ll>::iterator low_it = lower_bound(cows.begin(), cows.end(), j);
        int lowindx = low_it - cows.begin();

        indx--;
        val -= (cowspos[ogcows[indx]] + 1) * ogcows[indx];
        if(lowindx <= cowspos[ogcows[indx]]){
            val += (lowindx + 1) * j;
        }
        else{
            val += lowindx * j;
        }
        
        if(lowindx < cowspos[ogcows[indx]]){
            // for(int i = lowindx; i < cowspos[ogcows[indx]]; i++){
            //     val -= (i + 1) * cows[i];
            //     val += (i + 2) * cows[i];
            // }
            if(lowindx == 0){
                val += sumcows[cowspos[ogcows[indx]] - 1];
            }
            else{
                val += sumcows[cowspos[ogcows[indx]] - 1] - sumcows[lowindx - 1];
            }
        }
        else if(lowindx > cowspos[ogcows[indx]]){
            // for(int i = cowspos[ogcows[indx]] + 1; i < lowindx; i++){
            //     val -= (i + 1) * cows[i];
            //     val += i * cows[i];
            // }
            val -= sumcows[lowindx - 1] - sumcows[cowspos[ogcows[indx]]];
        }

        cout << val << endl;
    }

    return 0;
}