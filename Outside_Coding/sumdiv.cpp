#include <iostream>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

int lcm(int a, int b) {
    return (a / gcd(a, b)) * b;
}

const int MOD = 1e9 + 7;

ll result(ll a, ll b){
    a %= MOD;
    if(b == 0 || a == 1){
        return 1;
    }
    if(b % 2 == 0){
        ll tmp = result(a, b/2);
        return (tmp * tmp) % MOD;
    }
    else{
        return (a * result(a, b - 1)) % MOD;
    }
}

int main(){
    setIO("test");
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    ll a, b;
    cin >> a >> b;
    
    int res = 1;
    for(ll i = 2; i * i <= a; i++){
        if(a % i == 0){
            int ai = 0;
            while(a % i == 0){
                ai++;
                a /= i;
            }
            ll inv = result((i - 1 + MOD) % MOD, MOD - 2);
            ll sums = (result(i, (ai*(b%(MOD - 1)) + 1)%(MOD - 1)) - 1 + MOD) % MOD;
            res = (((sums * inv) % MOD) * res) % MOD;
        }
    }
    if(a > 1 and (a - 1) % MOD != 0){
        ll inv = result((a - 1 + MOD) % MOD, MOD - 2);
        ll sums = (result(a, (b + 1) % (MOD - 1)) - 1 + MOD) % MOD;
        res = (((sums * inv) % MOD) * res) % MOD;
    }
    else if(a > 1){
        res = (res * ((b + 1) % MOD)) % MOD;
    }
    
    cout << res << '\n';
}