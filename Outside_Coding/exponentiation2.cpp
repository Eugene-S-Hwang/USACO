//https://cses.fi/problemset/task/1712/

// #include <iostream>

// using namespace std;

// typedef long long ll;

// const ll mod = 1e9 + 7;

// int result(ll a, ll b, ll m){
//     if(b == 0){
//         return 1;
//     }
//     if(b % 2 == 0){
//         ll tmp = result(a, b/2, m);
//         return (tmp * tmp) % m;
//     }
//     else{
//         return (a * result(a, b - 1, m)) % m;
//     }
// }

// int main(){
//     int t;
//     cin >> t;

//     for(int _ = 0; _ < t; _++){
//         ll a, b, c;
//         cin >> a >> b >> c;
//         ll exp = result(b, c, mod - 1);
//         cout << result(a, exp, mod) << endl;
//     }
// }


// Attempt 2: 8/2/25
#include <iostream>

using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;

ll result(ll a, ll b, ll m){
    if(b == 0){
        return 1;
    }
    if(b % 2 == 0){
        ll tmp = result(a, b/2, m);
        return (tmp * tmp) % m;
    }
    else{
        return (a * result(a, b - 1, m)) % m;
    }
}

int main(){
    int t;
    cin >> t;
    while(t--){
        int a, b, c;
        cin >> a >> b >> c;

        ll exp = result(b, c, MOD - 1);
        cout << result(a, exp, MOD) << '\n';
    }
}