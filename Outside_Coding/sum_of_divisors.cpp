//https://cses.fi/problemset/task/1082

#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

int gcd(int a, int b){
    return b == 0 ? a : gcd(b, a % b);
}

const int mod = 1e9 + 7;
const int two = 500000004;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("test");

    ll n;
    cin >> n;

    ll result = 0;
    ll div = 1;
    while(div <= n){
        ll divnum = n / div;
        ll last = n / divnum;
        ll tmp = (((last + div) % mod) * ((last - div + 1) % mod) % mod) * two % mod;
        result = (result + divnum * tmp) % mod;
        div = last + 1;
    }

    cout << result << endl;
}