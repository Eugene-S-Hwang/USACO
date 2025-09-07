#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef pair<int, int> pii;

int n, k;
vector<int> sz;

int root(vector<int> &arr, int i){
    while(arr[i] != i){
        arr[i] = arr[arr[i]];
        i = arr[i];
    }
    return i;
}
bool find(vector<int> &arr, int a, int b){
    if(root(arr, a) == root(arr, b)){
        return 1;
    }
    return 0;
}
void dsunion(vector<int> &arr, int a, int b){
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
    setIO("jobs");
    cin >> n >> k;

    vector<int> farmers(k);
    sz.resize(k);
    priority_queue<pii, vector<pii>, greater<pii>> times;

    for(int i = 0; i < k; i++){
        farmers[i] = i;
    }
    int prev_time = -1, previndx = -1;
    for(int i = 0; i < n; i++){
        int t;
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

    int result_t = times.top().first;
    int result_root = times.top().second;
    while(times.top().first == result_t){
        pii f = times.top();
        dsunion(farmers, previndx, f.second);
        times.pop();
    }

    cout << result_t << endl;
    for(int i = 0; i < k; i++){
        if(root(farmers, i) == result_root){
            cout << 1;
        }
        else{
            cout << 0;
        }
    }

    return 0;
}