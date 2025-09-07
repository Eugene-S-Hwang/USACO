// https://cses.fi/problemset/task/1716

#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

const int MOD = 1e9 + 7;
const int MAX_N = 1e6 + 5;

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

vector<ll> facts(2 * MAX_N, 1);

int main(){
    // setIO("test");
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    for(ll i = 1; i < 2 * MAX_N; i++){
        facts[i] = (facts[i - 1] * i) % MOD;
    }

    int n, m;
    cin >> n >> m;
    
    ll num = facts[n + m - 1];
    ll denom = (facts[m] * facts[n - 1]) % MOD;
    cout << (num * expo(denom, MOD - 2)) % MOD << '\n';
}