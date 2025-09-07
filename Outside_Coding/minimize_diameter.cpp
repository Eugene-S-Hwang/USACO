#include <iostream>
#include <vector>
#include <set>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

// int main(){
//     setIO("test");
//     int n;
//     for(int i = 0;i < n; i++){

//     }
// }



/** @return the farthest node and its distance from the given node. */
pair<int, int> dfs(const vector<vector<int>> &tree, int node = 1,
                   int previous = 0, int length = 0) {
	pair<int, int> max_path = {node, length};
	for (const int &i : tree[node]) {
		if (i == previous) { continue; }
		pair<int, int> other = dfs(tree, i, node, length + 1);
		if (other.second > max_path.second) { max_path = other; }
	}
	return max_path;
}

int main() {
    setIO("test");
	int n;
	cin >> n;
	vector<vector<int>> tree1(n + 1);
	for (int i = 0; i < n - 1; i++) {
		int u, v;
		cin >> u >> v;
		tree1[u].push_back(v);
		tree1[v].push_back(u);
	}
	int m;
	cin >> m;
	vector<vector<int>> tree2(m + 1);
	for (int i = 0; i < m - 1; i++) {
		int u, v;
		cin >> u >> v;
		tree2[u].push_back(v);
		tree2[v].push_back(u);
	}

	int tree1_start = dfs(tree1).first;
	int tree2_start = dfs(tree2).first;
	int tree1_diameter = dfs(tree1, tree1_start).second;
	int tree2_diameter = dfs(tree2, tree2_start).second;
	// (x + 1) / 2 divides by 2 and rounds up
	int added_edge_diameter =
	    (tree1_diameter + 1) / 2 + (tree2_diameter + 1) / 2 + 1;

	cout << max({tree1_diameter, tree2_diameter, added_edge_diameter}) << endl;
}