#include <iostream>
#include <vector>
#include <queue>
#include <set>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}
typedef long long ll;
typedef pair<ll, ll> pii;

int n, k;
vector<ll> sz;

int root(vector<ll> &arr, int i){
    while(arr[i] != i){
        arr[i] = arr[arr[i]];
        i = arr[i];
    }
    return i;
}
void dsunion(vector<ll> &arr, int a, int b){
    int roota = root(arr, a);
    int rootb = root(arr, b);
    if(roota == rootb){
        return;
    }

    if(sz[roota] > sz[rootb]){
        arr[rootb] = arr[roota];
        sz[roota] += sz[rootb];
    }
    else{
        arr[roota] = arr[rootb];
        sz[rootb] += sz[roota]; 
    }
}

int main(){
    // setIO("interview");
    cin >> n >> k;

    vector<ll> farmers(k);
    sz.resize(k);
    priority_queue<pii, vector<pii>, greater<pii>> times;

    for(int i = 0; i < k; i++){
        farmers[i] = i;
    }

    ll prev_time = -1;
    ll previndx = -1;
    for(int i = 0; i < n; i++){
        ll t;
        cin >> t;

        if(i < k){
            times.push(make_pair(t, i));
        }
        else{
            pii f = times.top();
            if(f.first == prev_time){
                dsunion(farmers, previndx, f.second);
            }
            else{
                prev_time = f.first;
                previndx = f.second;
            }

            f.first += t;
            times.pop();
            times.push(f);
        }
    }

    ll result_t = times.top().first;
    ll indx = times.top().second;
    while(times.top().first == result_t){
        pii f = times.top();
        dsunion(farmers, indx, f.second);
        times.pop();
    }
    ll result_root = root(farmers, indx);

    cout << result_t << endl;

    for(int i = 0; i < k; i++){
        if(root(farmers, i) == result_root){
            cout << 1;
        }
        else{
            cout << 0;
        }
    }
    cout << endl;

    return 0;
}