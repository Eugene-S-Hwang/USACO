#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
vector<int> pots, potnums;
vector<vector<int>> roads;
vector<int> leaves;

int countleaves(int cur, int par){
    if(roads[cur].size() == 1 && roads[cur][0] == par){
        leaves[cur] = 1;
        return 1;
    }
    int sum = 0;
    for(int next : roads[cur]){
        if(next == par){
            continue;
        }
        sum += countleaves(next, cur);
    }
    leaves[cur] = sum;
    return sum;
}

int countpots(int cur, int par){
    int sum = 0;
    for(int next : roads[cur]){
        if(next == par){
            continue;
        }
        sum += countpots(next, cur);
    }
    sum += potnums[cur];
    return leaves[cur] < sum ? leaves[cur] : sum;
}

int main(){
    // setIO("potion");
    cin >> n;
    leaves.resize(n);
    potnums.resize(n);
    
    for(int i = 0; i < n; i++){
        int a;
        cin >> a;
        a--;
        pots.push_back(a);
    }
    roads.resize(n);

    for(int i = 0; i < n - 1; i++){
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        roads[a].push_back(b);
        roads[b].push_back(a);
    }

    int lnum = countleaves(0, -1);

    for(int i= 0; i < lnum; i++){
        potnums[pots[i]]++;
    }
    
    cout << countpots(0, -1) << endl;
}