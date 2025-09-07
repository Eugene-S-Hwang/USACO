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

int main(){
    // setIO("1");
    int n;
    cin >> n;

    vector<int> arr(n + 1);
    vector<int> c(n + 1);
    map<int, ll> count;
    map<int, vector<int>> lst;
    for(int i = 0; i < n; i++){
        cin >> arr[i + 1];
        lst[arr[i + 1]].push_back(i + 1);
    }
    for(int i = 0; i < n; i++){
        cin >> c[i + 1];

        if(arr[i + 1] == i + 1){
            count[arr[i + 1]] = -1;
        }
        else if(count[i + 1] != -1){
            count[arr[i + 1]] += c[i + 1];
        }
    }

    vector<pii> check;
    for(auto p: count){
        check.push_back(p);
    }
    sort(check.begin(), check.end(), desc);

    vector<int> indx(n + 1);
    for(int i = 0; i < check.size(); i++){
        indx[check[i].first] = i;
    }

    vector<int> changeindx(n + 1, 0);
    // map<int, int> changeall;

    ll result = 0;
    for(auto p : check){
        int x = p.first;
        ll cost = p.second;
        if(cost <= 0){
            continue;
        }

        if(c[x] > cost){
            result += cost;
            // changeall[x] = 1;
            vector<int> chng = lst[x];
            for(int i = 0; i < chng.size(); i++){
                check[indx[chng[i]]].second = -1;
                changeindx[chng[i]] = 1;
            }
        }
        else{
            result += c[x];
            check[indx[arr[x]]].second -= c[x];
            if(changeindx[x]){
                result -= c[x];
            }
            changeindx[x] = 1;
            check[indx[x]].second = -1;
        }
    }

    cout << result << '\n';
}