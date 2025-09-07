// #include <iostream>
// #include <vector>

// using namespace std;

// void setIO(string s) {
// 	freopen((s + ".in").c_str(), "r", stdin);
// 	freopen((s + ".out").c_str(), "w", stdout);
// }

// typedef long long ll;

// int n;
// vector<ll> bales;
// vector<vector<ll>> roads;
// vector<ll> subtree_total;
// vector<vector<ll>> result;
// ll avg = 0;

// void dfs_fill_subtrees(int node=0,  int parent=0) {
//     subtree_total[node] = bales[node] - avg;
//     for (int child: roads[node]) {
//         if (child !=parent) {
//             dfs_fill_subtrees(child, node);
//             subtree_total[node] += subtree_total[child];
//         }
//     }
// }

// void dfs_make_orders(int node=0, int par = 0){
//     for(int child: roads[node]){
//         if(child != par){
//             if(subtree_total[child] >= 0){
//                 dfs_make_orders(child, node);
//             }
//             if(subtree_total[child] > 0){
//                 result.push_back({child + 1, node + 1, subtree_total[child]});
//             }
//             // subtree_total[node] += subtree_total[child];
//             // subtree_total[child] = 0;
//         }
//     }
//     for(int child: roads[node]){
//         if(child != par && subtree_total[child] < 0){
//             result.push_back({node + 1, child + 1, -subtree_total[child]});
//             dfs_make_orders(child, node);
//         }
//     }
// }


// int main(){
//     // setIO("barntree");
//     cin >> n;
//     roads.resize(n);
//     subtree_total.resize(n);

//     for(int i = 0 ; i < n; i++){
//         ll b;
//         cin >> b;
//         bales.push_back(b);
//         avg += b;
//     }
//     avg /= n;

//     for(int i = 0; i < n - 1; i++){
//         int a, b;
//         cin >> a >> b;
//         a--;
//         b--;
//         roads[a].push_back(b);
//         roads[b].push_back(a);
//     }

//     dfs_fill_subtrees();
//     dfs_make_orders();
//     cout << result.size() << endl;
//     for(int i = 0; i < result.size(); i++){
//         cout << result[i][0] << " " << result[i][1] << " " << result[i][2] << endl;
//     }
// }

#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

int n;
ll avg = 0;
vector<ll> hays, sums;
vector<vector<int>> roads;
vector<vector<ll>> results;

void dfs(int indx, int par){
    // ll sum = 0;
    // for(ll next: roads[indx]){
    //     if(next != par){
    //         sum += dfs(next, indx);
    //     }
    // }
    // sum += hays[indx];
    // sums[indx] = sum;

    // return sum;

    sums[indx] = hays[indx] - avg;
    for(ll next: roads[indx]){
        if(next != par){
            dfs(next, indx);
            sums[indx] += sums[next];
        }
    }
}

void moves(int indx, int par){
    for(ll next: roads[indx]){
        if(next != par && sums[next] >= 0){
            moves(next, indx);
            if(sums[next] > 0){
                results.push_back({next, indx, sums[next]});
            }
        }
    }

    for(ll next: roads[indx]){
        if(next != par && sums[next] < 0){
            results.push_back({indx, next, -sums[next]});
            moves(next, indx);
        }
    }

    
}

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("barntree");
    cin >> n;
    roads.resize(n);
    sums.resize(n);

    for(int i =0; i < n; i++){
        ll h;
        cin >> h;
        hays.push_back(h);
        avg += h;
    }
    avg /= n;

    // for(int i = 0; i < n; i++){
    //     hays[i] -= avg;
    // }

    for(int i = 0; i < n - 1; i++){
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        roads[a].push_back(b);
        roads[b].push_back(a);
    }    

    dfs(0, -1);
    moves(0, -1);

    cout << results.size() << endl;
    for(int i= 0; i < results.size(); i++){
        cout << results[i][0] + 1 << " " << results[i][1] + 1 << " " << results[i][2] << "\n";
    }
}