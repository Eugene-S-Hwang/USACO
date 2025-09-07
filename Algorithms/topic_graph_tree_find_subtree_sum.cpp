/*

0(2) -------1(-1) ----------- 2(4)
              |
              |
              |
              3(4) ----- 4(-2)
              |
              |
              |
              5(-1) ----- 6(1)

if root is 0,
subtree_total[5] --> -1 + 1 = 0 (all node weight sum including itself)


*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <limits.h>


using namespace std;

int n=7;
vector<int> subtree_tot(n);
vector<vector<int> > adj = { {1},\
                             {0, 2, 3},\
                             {1},\
                             {1, 4, 5},\
                             {3},\
                              {3, 6},\
                               {5} };

vector<int> h = {2, -1, 4, 4, -2, -1, 1};

void dfs_fill_subtrees(int node=0,  int parent=0) {
    subtree_tot[node] = h[node];
    for (int child: adj[node]) {
        if (child !=parent) {
            dfs_fill_subtrees(child, node);
            subtree_tot[node] += subtree_tot[child];
        }
    }

}


int main() {
    dfs_fill_subtrees(0, -1);


    for (int i=0; i<n; i++){
        cout << subtree_tot[i] << " ";
    }
    


    return 0;
}