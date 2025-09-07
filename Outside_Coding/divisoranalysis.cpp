// #include <iostream>
// #include <cmath>

// using namespace std;

// typedef long long ll;

// const int mod = 1e9 + 7;

// void setIO(string s) {
// 	freopen((s + ".in").c_str(), "r", stdin);
// 	freopen((s + ".out").c_str(), "w", stdout);
// } 

// ll expo(ll a, ll b, ll m){
//     if(b == 0){
//         return 1;
//     }
//     if(b % 2 == 0){
//         ll tmp = expo(a, b/2, m);
//         return (tmp * tmp) % m;
//     }
//     else{
//         return (a * expo(a, b - 1, m)) % m;
//     }
// }

// int main(){
//     // setIO("test");
//     int n;
//     cin >> n;

//     ll phi = 500000002; // phi of mod - 1
//     ll num = 1;
//     ll fact = 1;
//     ll sumfact = 1;
//     bool sq = 1;
//     ll totalfact = 1;
//     ll sqrtnum = 1;
//     for(int i = 0; i < n; i++){
//         ll x, k;
//         cin >> x >> k;
//         fact = (fact * (k + 1)) % mod;
//         totalfact = (totalfact * (k + 1)) % (mod - 1);
//         ll numer = (expo(x, k + 1, mod) - 1) % mod;
//         ll denom = expo(x - 1, mod - 2, mod);
//         ll tmp = (numer * denom) % mod;
//         sumfact = (sumfact * tmp) % mod;
//         num = (num * expo(x, k, mod)) % mod;

//         if(sq == 1){
//             sqrtnum = (sqrtnum * expo(x, k/2, mod)) % mod;
//         }
//         if(k % 2){
//             sq = 0;
//         }
//     }
    
//     ll prodfact = 1;
//     if(!sq){
//         totalfact = (totalfact * expo(2, phi - 1, mod - 1)) % (mod - 1);
//         prodfact = expo(num, totalfact, mod);
//     }
//     else{
//         totalfact--;
//         totalfact = (totalfact * expo(2, phi - 1, mod - 1)) % (mod - 1);
//         prodfact = expo(num, totalfact, mod);
//         prodfact = (prodfact * sqrtnum) % mod;
//     }

//     cout << fact << " " << sumfact << " " << prodfact << endl;
// }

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

ll power(ll a, ll b){
    a %= MOD;
    if(b == 0 || a == 1){
        return 1;
    }
    if(b % 2 == 0){
        ll tmp = power(a, b/2);
        return (tmp * tmp) % MOD;
    }
    else{
        return (a * power(a, b - 1)) % MOD;
    }
}

int main(){
    // setIO("test");
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    ll num = 1;
    ll sum = 1;
    ll prod = 1;
    ll n_sqrt = 1;
    ll find_prod = 1;
    bool sq = 1;

    for(int i = 0; i < n; i++){
        int x, k;
        cin >> x >> k;

        if(k % 2 != 0 && sq == 1){
            sq = 0;
            find_prod = (find_prod * (k + 1)/2) % (MOD - 1);
        }
        else{
            find_prod = (find_prod * (k + 1)) % (MOD - 1);
        }
        num = (num * (k + 1)) % MOD;
        ll inv = power(x - 1, MOD - 2);
        ll sums = (power(x, k + 1) - 1 + MOD) % MOD;
        sum = ((sums * inv) % MOD * sum) % MOD;
        prod = (power(x, k) * prod) % MOD;
        n_sqrt = (power(x, k/2) * n_sqrt) % MOD;
    }

    if(!sq){
        prod = power(prod, find_prod);
    }
    else{
        prod = power(n_sqrt, find_prod);
    }

    cout << num << " " << sum << " " << prod << '\n';
}