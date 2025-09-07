//https://cses.fi/problemset/task/1668

#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

int n, m;
vector<int> result;
vector<vector<int>> friends;
bool impossible = 0;

void team_assign(int indx, int val){
    if(impossible){
        return;
    }
    result[indx] = val + 1;
    for(int i = 0; i < friends[indx].size(); i++){
        if(result[friends[indx][i]] == 0){
            team_assign(friends[indx][i], !val);
        }
        else if(result[friends[indx][i]] == val + 1){
            impossible = 1;
            return;
        }
    }
}

int main(){
    // setIO("test");
    cin >> n >> m;
    result.resize(n);
    friends.resize(n);

    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        friends[--a].push_back(--b);
        friends[b].push_back(a);
    }

    for(int i = 0; i < n; i++){
        if(result[i] == 0){
            team_assign(i, 0);
            if(impossible){
                break;
            }
        }
    }

    if(!impossible){
        for(int i = 0; i < n; i++){
            cout << result[i] << " ";
        }
    }
    else{
        cout << "IMPOSSIBLE" << endl;
    }

}