// #include <iostream>
// #include <vector>

// using namespace std;

// void setIO(string s) {
// 	freopen((s + ".in").c_str(), "r", stdin);
// 	freopen((s + ".out").c_str(), "w", stdout);
// }

// typedef long long ll;

// ll mx = 5e6 + 1;
// vector<int>  min_turns(mx, 0);
// vector<int> prime(mx, 1);
// // vector<int> composite(mx, 0);
// vector<int> max_mod {2, 1, 2, 3};


// int main(){
//     // setIO("barn");
//     int t;
//     cin >> t;

//     for(ll i = 2; i < mx; i++){
//         if(prime[i]){
//             for(ll j = i * i; j < mx; j += i){
//                 prime[j] = 0;
//             }
//             max_mod[i % 4] = i;
//         }
//         min_turns[i] = (i - max_mod[i % 4]) / 2 + 1;
//     }

//     // for(int i = 2; i < mx; i++) {
// 	// 	if(!composite[i]) {
// 	// 		for(int j = i; j < mx; j += i) {
// 	// 			composite[j] = true;
// 	// 		}
// 	// 		max_mod[i % 4] = i;
// 	// 	}
// 	// 	min_turns[i] = (i - max_mod[i % 4]) / 2 + 1;
// 	// }

//     min_turns[1] = 1;
//     for(int i = 0; i < t; i++){
//         int n;
//         cin >> n;
//         int ans = mx;
//         for(int i = 0; i < n; i++){
//             int c;
//             cin >> c;
//             if(min_turns[c] / 2 < ans /2 ){
//                 ans = min_turns[c];
//             }
//         }

//         if(ans % 2 == 1){
//             cout << "Farmer John" << endl;
//         }
//         else{
//             cout << "Farmer Nhoj" << endl;
//         }
//     }
// }

#include <iostream>
#include <vector>
#include <climits>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

vector<int> isprime(5e6, 1);
vector<int> maxmod4 {2, 1, 2, 3};
vector<int> minturns(5e6, 1);

int main(){
    // setIO("barn");
    for(int i = 2; i < 5e6; i++){
        if(isprime[i]){
            for(int j = i * 2; j < 5e6; j+=i){
                isprime[j] = 0;
            }

            maxmod4[i % 4] = i;
        }
        minturns[i]= (i - maxmod4[i % 4]) /2 + 1;
    }
    
    int t;
    cin >> t;
    for(int _ = 0; _ < t; _++){
        int n;
        cin >> n;
        vector<int> barns;
        for(int i = 0; i < n; i++){
            int a;
            cin >> a;
            barns.push_back(a);
        }

        int ans = INT_MAX;
        for(int i = 0; i < n; i++){
            if(minturns[barns[i]] / 2 < ans/2){
                ans = minturns[barns[i]];
            }
        }

        if(ans % 2 == 1){
            cout << "Farmer John" << endl;
        }
        else{
            cout << "Farmer Nhoj" << endl;
        }
    }
}