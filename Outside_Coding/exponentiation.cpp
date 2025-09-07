#include <iostream>

using namespace std;

typedef long long ll;

const int mod = 1e9 + 7;

int result(ll a, ll b){
    if(b == 0){
        return 1;
    }
    if(b % 2 == 0){
        ll tmp = result(a, b/2);
        return (tmp * tmp) % mod;
    }
    else{
        return (a * result(a, b - 1)) % mod;
    }
}

int main(){
    int t;
    cin >> t;

    for(int _ = 0; _ < t; _++){
        ll a, b;
        cin >> a >> b;
        cout << result(a, b) << endl;
    }
}