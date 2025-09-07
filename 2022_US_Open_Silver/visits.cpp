#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
vector<int> cows, vs, visited;
vector<vector<int>> connected;

void check(int c){
    if(visited[c]){
        return;
    }
    visited[c] = 1;
    for(int i: connected[c]){
        check(i);
    }
}

int min_cycle(int curr){
    int y = cows[curr];
	int z = cows[y];
	while (y != z) {
		y = cows[y];
		z = cows[cows[z]];
	}
	// y is now an element that is in the cycle
	int min_v = vs[y];
	y = cows[y];

	// traverse the cycle to find the cow with the minimum v_i value
	while (y != z) {
		min_v = min(min_v, vs[y]);
		y = cows[y];
	}
	// mark every node in this connected component as visited
	check(y);
	return min_v;
}

int main(){
    // setIO("visits");
    cin >> n;
    cows.resize(n);
    vs.resize(n);
    visited.resize(n, 0);
    connected.resize(n);

    ll result = 0;
    for(int i = 0; i < n; i++){
        cin >> cows[i] >> vs[i];
        cows[i]--;
        connected[cows[i]].push_back(i);
        result += vs[i];
    }

    for(int i = 0; i < n; i++){
        if(!visited[i]){
            result -= min_cycle(i);
        }
    }

    cout << result << endl;
}