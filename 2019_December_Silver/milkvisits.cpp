#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n, m;
string cows;
vector<int> barns, sz;

int root(int a){
    while(barns[a] != a){
        barns[a] = barns[barns[a]];
        a = barns[a];
    }
    return a;
}
void dsunion(int a, int b){
    int roota = root(a);
    int rootb = root(b);
    if(sz[roota] > sz[rootb]){
        barns[rootb] = roota;
        sz[roota] += sz[rootb];
    }
    else{
        barns[roota] = rootb;
        sz[rootb] += sz[roota];
    }
}

int main(){
    setIO("milkvisits");
    cin >> n >> m;
    cin >> cows;
    for(int i = 0; i < n; i++){
        barns.push_back(i);
    }
    sz.resize(n, 1);

    for(int i = 0; i < n - 1; i++){
        int a, b;
        cin >> a >> b;
        if(cows[--a] == cows[--b]){
            dsunion(a, b);
        }
    }
    
    string result = "";
    for(int i = 0; i < m; i++){
        int a, b;
        char c;
        cin >> a >> b >> c;
        a--;
        b--;
        if(cows[a] == c || cows[b] == c || root(a) != root(b)){
            result += '1';
        }
        else{
            result += '0';
        }
    }

    cout << result << endl;
}