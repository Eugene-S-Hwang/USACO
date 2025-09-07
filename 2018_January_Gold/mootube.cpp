#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

typedef long long ll;

int n;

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
    setIO("mootube");

    int q;
    cin >> n >> q;

    vector<int> parents;
    for(int i = 0; i < n + 1; i++){
        parents.push_back(i);
    }
    
}