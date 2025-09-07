#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}



int main(){
    // setIO("fieldday");

    int n, c;
    cin >> c >> n;

    vector<int> cows, dist_ys;

    int pw = 1;
    for(int i = 0; i < n; i++){
        string team;
        cin >> team;
        pw = 1;
        int val = 0, antival;
        for(int i = c - 1; i >= 0; i--){
            if(team[i] == 'G'){
                val += pw;
            }
            pw *= 2;
        }

        cows.push_back(val);
    }
    dist_ys.resize(1 << c, c);

    for(int i = 0; i < n; i++){
        dist_ys[cows[i]] = 0;
    }

    for(int i = 0; i < c; i++){
        for(int j = 0; j < (1 << c); j++){
            dist_ys[j ^ (1 << i)] = min(dist_ys[j ^ (1 << i)], dist_ys[j] + 1);
        }
    }
    for(int i = 0; i < n; i++){
        cout << c - dist_ys[cows[i] ^ ((1 << c) - 1)] << endl;
    }
    
}