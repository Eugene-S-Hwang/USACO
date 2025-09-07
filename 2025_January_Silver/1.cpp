#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("1");
    int n;
    cin >> n;

    vector<vector<int>> arr(n + 1);
    vector<int> as(n);
    for(int i = 0; i < n; i++){
        cin >> as[i];
        arr[as[i]].push_back(i);
    }

    vector<vector<int>> doc(n + 1);
    vector<int> bs(n);
    for(int i = 0; i < n; i++){
        cin >> bs[i];
        doc[bs[i]].push_back(i);
    }

    ll result = 0;
    for(int i= 0; i < n; i++){
        if(as[i] == bs[i]){
            if(i != 0){
                result += i * (i + 1)/2;
            }
            if(i != n - 1){
                result += (n - i) * (n - i + 1)/2;
            }
        }
        else{
            
        }
    }

    
}