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
vector<int> barns;
vector<pii> connect;
vector<vector<int>> connectednodes;
vector<int> sz;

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
    setIO("closing");
    cin >> n >> m;
    sz.resize(n, 1);
    connectednodes.resize(n);

    for(int i = 0; i < n; i++){
        barns.push_back(i);
    }
    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        connect.push_back({--a, --b});
    }

    vector<int> closings, time_closings(n, 0);
    for(int i = 0; i < n; i++){
        int b;
        cin >> b;
        b--;
        closings.push_back(b);
        time_closings[b] = i;
    }

    for(int i = 0; i < m; i++){
        int n1 = connect[i].first, n2 = connect[i].second;
        if(time_closings[n1] > time_closings[n2]){
            connectednodes[n2].push_back(n1);
        }
        else{
            connectednodes[n1].push_back(n2);
        }
    }

    int num_group = 0;
    vector<string> result;
    for(int i = n - 1; i >= 0; i--){
        int b = closings[i];
        num_group++;
        for(int j = 0; j < connectednodes[b].size(); j++){
            int node = connectednodes[b][j];
            if(root(node) != root(b)){
                dsunion(node, b);
                num_group--;
            }
        }
        if(num_group <= 1){
            result.push_back("YES");
        }
        else{
            result.push_back("NO");
        }
    }

    for(int i = n - 1; i >= 0; i--){
        cout << result[i] << endl;
    }
}