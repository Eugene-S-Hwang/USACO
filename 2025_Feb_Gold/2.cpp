#include <iostream>
#include <vector>
#include <cmath>
#include <map>
#include <algorithm>

using namespace std;
typedef long long ll;
typedef pair<int, ll> pii;


void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

bool desc(const pii& a, const pii& b){
    return a.second > b.second;
}

const int mod = 1e9 + 7;

int main(){
    setIO("2");
    int n;
    cin >> n;

    
}