// #include <iostream>
// #include <vector>
// #include <algorithm>
// #include <queue>
// #include <unordered_set>

// using namespace std;
// typedef long long ll;

// void setIO(string s) {
// 	freopen((s + ".in").c_str(), "r", stdin);
// 	freopen((s + ".out").c_str(), "w", stdout);
// }


// ll n, m, k;
// vector<vector<ll>> cows;

// bool sortllvector(const vector<ll> &a, const vector<ll> &b){
//     return (a[0] > b[0]);
// }

// int main(){
//     // setIO("bovine");
//     cin >> n >> m >> k;
//     for(int i = 0; i < n; i++){
//         ll w, a;
//         cin >> w >> a;
//         cows.push_back({w, a});
//     }
//     sort(cows.begin(), cows.end(), sortllvector);

//     priority_queue<vector<ll>> towers;
//     towers.push({2000000000000000000, m});

//     ll result = 0;
//     for(int i = 0; i < n; i++){
//         ll w = cows[i][0], a = cows[i][1];
//         ll remaining = a;
//         bool remaining_tower = 0;
//         ll cnt = 0;

//         while(!towers.empty() && remaining > 0 && w + k <= towers.top()[0]){
//             if(remaining >= towers.top()[1]){
//                 remaining -= towers.top()[1];
//                 cnt += towers.top()[1];
//                 towers.pop();
//             }
//             else{
//                 cnt += remaining;
//                 remaining_tower = 1;
//                 break;
//             }
//         }

//         if(remaining_tower){
//             ll topw = towers.top()[0], topa = towers.top()[1];
//             towers.pop();
//             towers.push({topw, topa - remaining});
//         }
//         if(cnt > 0){
//             towers.push({w, cnt});
//             result += cnt;
//         }
//     }
    
//     cout << result << endl;
// }

//Version 2: 12/5/24

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_set>
#include <climits>

using namespace std;
typedef pair<int, int> pii;
typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    ios::sync_with_stdio(false);
	cin.tie(0);
    // setIO("bovine");
    int n, m, k;
    cin >> n >> m >> k;

    vector<pii> cows;
    for(int i = 0; i < n; i++){
        int a, w;
        cin >> w >> a;
        cows.push_back({w, a});
    }
    sort(cows.begin(), cows.end(), greater<pii>());

    ll result = 0;
    priority_queue<pii> towers;
    towers.push({INT_MAX, m});
    for(int i = 0; i < n; i++){
        int w = cows[i].first, a = cows[i].second;
        int remaining = a;
        while(!towers.empty() && w <= towers.top().first - k && remaining > 0){
            pii c = towers.top();
            if(c.second > remaining){
                towers.pop();
                towers.push({c.first, c.second - remaining});
                remaining = 0;
            }
            else{
                remaining -= c.second;
                towers.pop();
            }
        }

        if(a - remaining > 0){
            towers.push({w, a - remaining});
            result += a - remaining; 
        }
    }

    cout << result << '\n';
}