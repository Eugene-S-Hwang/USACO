#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
vector<int> barns;
vector<int> d;
vector<vector<int>> connects;

void dfs(int indx, int depth, int prev){
    d[indx] = depth;
    for(int i = 0; i < connects[indx].size(); i++){
        if(connects[indx][i] != prev){
            dfs(connects[indx][i], depth+1, indx);
        }
    }
}

int main(){
    setIO("clocktree");
    cin >> n;
    connects.resize(n);
    d.resize(n);
    
    for(int i = 0; i < n; i++){
        int b;
        cin >> b;
        barns.push_back(b);
    }

    for(int i = 0; i < n - 1; i++){
        int a, b;
        cin >> a >> b;
        connects[--a].push_back(--b);
        connects[b].push_back(a);
    }

    dfs(0, 0, -1);

    int se = 0, so = 0, n1 = 0, n2 = 0;
    for(int i = 0; i < n; i++){
        if(d[i] % 2 == 1){
            so += barns[i];
            n2++;
        }
        else{
            se += barns[i];
            n1++;
        }
    }

    if(se%12 == so % 12){
        cout << n << endl;
    }
    else if((se + 1) % 12 == so% 12){
        cout << n2 << endl;
    }
    else if(se % 12 == (so + 1) % 12){
        cout << n1 << endl;
    }
    else{
        cout << 0 << endl;
    }
}