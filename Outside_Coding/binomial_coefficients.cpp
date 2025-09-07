// https://cses.fi/problemset/task/1079/

#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

const int MOD = 1e9 + 7;

int expo(ll a, ll b){
    if(b == 0){
        return 1;
    }
    if(b % 2 == 0){
        ll tmp = expo(a, b/2);
        return (tmp * tmp) % MOD;
    }
    else{
        return (a * expo(a, b - 1)) % MOD;
    }
}

vector<ll> facts(1e6 + 1);

int main(){
    // setIO("test");
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll res = 1;
    facts[0] = 1;
    for(int i = 1; i < 1e6 + 1; i++){
        res = (res * i) % MOD;
        facts[i] = res;
    }
    
    int n;
    cin >> n;
    for(int i = 0; i < n; i++){
        int b, a;
        cin >> a >> b;

        ll a_fact = facts[a];
        ll denom = (facts[b] * facts[a - b]) % MOD;

        cout << (a_fact * expo(denom, MOD - 2)) % MOD << '\n';
    }
}