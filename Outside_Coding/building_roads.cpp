//https://cses.fi/problemset/task/1666/

#include <iostream>
#include <vector>
#include <set>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

int n, m;
vector<int> comps, sz;
vector<vector<int>> roads;
vector<int> visited(n, 0);

int root(int indx){
    while(comps[indx] != indx){
        comps[indx] = comps[comps[indx]];
        indx = comps[indx];
    }
    return indx;
}

void connect(int a, int b){
    int ra = root(a), rb = root(b);
    if(sz[ra] < sz[rb]){
        comps[ra] = comps[rb];
        sz[rb] += sz[ra];
    }
    else{
        comps[rb] = comps[ra];
        sz[ra] += sz[rb];
    }
}

int main(){
    // setIO("test");
    cin >> n >> m;
    for(int i = 0; i < n; i++){
        comps.push_back(i);
    }
    sz.resize(n, 1);

    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        connect(a, b);
    }
    
    set<int> roots;
    for(int i = 0; i < n; i++){
        roots.insert(root(i));
    }

    cout << roots.size() - 1 << endl;

    set<int>::iterator itr;
    set<int>::iterator beg = roots.begin();
    for(itr = next(roots.begin()); itr != roots.end(); itr++){
        cout << *beg + 1 << " " << *itr + 1<< endl;
    }

}