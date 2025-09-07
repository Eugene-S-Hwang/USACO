//https://codeforces.com/problemset/problem/1536/C

#include <iostream>
#include <string>
#include <map>

using namespace std;

typedef pair<int, int> pii;


int gcd(int a, int b){
    return b == 0 ? a : gcd(b, a % b);
}

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("test");
    int t;
    cin >> t;

    for(int _ = 0; _ < t; _++){
        int l;
        cin >> l;
        string s;
        cin >> s;

        map<pii, int> prev;

        int d = 0, k = 0;

        for(int i = 0; i < l; i++){
            if(s[i] == 'D'){
                d++;
            }
            else{
                k++;
            }

            int countgcd = gcd(d, k);
            cout << ++prev[make_pair(d/countgcd, k/countgcd)] << " ";
        }

        cout << '\n';
    }
}