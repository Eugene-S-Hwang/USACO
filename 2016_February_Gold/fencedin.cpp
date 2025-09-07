#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef long long ll;

int a, b, n, m;
vector<int> ha, va;

int id(int r, int c){
    return r * m + c;
}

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

    if(a != b){
        arr[rootb] = roota;
    }
}

int main(){
    setIO("fencedin");
    cin >> a >> b >> n >> m;
    ha.resize(m + 1);
    va.resize(n + 1);

    for(int i = 0; i < n; i++){
        cin >> va[i];
    }
    for(int i = 0; i < m; i++){
        cin >> ha[i];
    }

    sort(ha.begin(), ha.end());
    sort(va.begin(), va.end());

    for(int i = 0; i < n; i++){
        va[i] = va[i + 1] - va[i];
    }
    va[n] = b - va[n];

    for(int i = 0; i < m; i++){
        ha[i] = ha[i + 1] - ha[i];
    }
    ha[m] = a - ha[m];

    sort(va.begin(), va.end());
    sort(ha.begin(), ha.end());
    n++;
    m++;
    
    vector<int> parents;
    for(int i = 0; i < n * m; i++){
        parents.push_back(i);
    }

    ll result = 0;
    int vi = 0, hi = 0;
    int edges = 0;
    while(edges < n * m - 1){
        if(hi == m || (vi < n && va[vi] < ha[hi])){
            for(int i = 0; i < m - 1; i++){
                if(!find(parents, id(vi, i), id(vi, i + 1))){
                    result += va[vi];
                    dsunion(parents, id(vi, i), id(vi, i + 1));
                    edges++;
                }
            }
            vi++;
        }
        else{
            for(int i = 0; i < n - 1; i++){
                if(!find(parents, id(i, hi), id(i + 1, hi))){
                    result += ha[hi];
                    dsunion(parents, id(i, hi), id(i + 1, hi));
                    edges++;
                }
            }
            hi++;
        }
    }

    cout << result << endl;
}