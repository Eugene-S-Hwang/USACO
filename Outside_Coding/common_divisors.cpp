//https://cses.fi/problemset/task/1081/ 

#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

int gcd(int a, int b){
    return b == 0 ? a : gcd(b, a % b);
}

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("test");
    int n;
    cin >> n;

    vector<int> nums(1e6 + 1, 0);
    for(int i = 0; i < n; i++){
        int x;
        cin >> x;
        nums[x]++;

        // for(int j = 1; j * j <= x; j++){
        //     if(x % j == 0){
        //         factors[j]++;
        //         if(j * j != x){
        //             factors[x / j]++;
        //         }
        //     }
        // }
    }

    ll result = 1;
    for(int i = 1e6; i > 1; i--){
        int div = 0;
        bool check = 0;
        for(int j = i; j < 1e6 + 1; j+=i){
            div += nums[j];
            if(div >= 2){
                check = 1;
                break;
            }
        }
        if(check){
            result = i;
            break;
        }
    }

    cout << result << endl;
}