#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // setIO("3");
    int n;
    cin >> n;

    vector<int> check(2 * n + 1, 0);
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            check[i + j]++;
        }
    }
    
    vector<vector<int>> grid(n, vector<int>(n));
    vector<int> count(2 * n + 1, 0);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> grid[i][j];
            count[grid[i][j]]++;
        }
    }

    vector<int> bad(2 * n + 1, 0);
    for(int i = 2; i <= 2 * n; i++){
        if(count[i] != check[i]){
            bad[i] = 1;
        }
    }

    vector<int> rplc(2 * n + 1, -1);
    vector<int> replaces(2 * n + 1, 0);
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(bad[grid[i][j]] == 1){
                int cnt = count[grid[i][j]];
                if(bad[cnt + 1] && replaces[cnt + 1] == 0){
                    rplc[grid[i][j]] = cnt + 1;
                    replaces[cnt + 1] = 1;
                    // rplc[cnt + 1] = grid[i][j];
                }
                else if(bad[2 * n - cnt + 1] && replaces[2 * n - cnt + 1] == 0){
                    rplc[grid[i][j]] = 2 * n - cnt + 1;
                    replaces[2 * n - cnt + 1] = 1;
                    // rplc[2 * n - cnt + 1] = grid[i][j];
                }

                grid[i][j] = rplc[grid[i][j]];
            }
        }
    }

    vector<int> rplc2(2 * n + 1, 0);
    for(int i = 0; i < n; i++){
        vector<int> row = grid[i];
        vector<int> missing;
        sort(row.begin(), row.end());
        int indx = 0;
        for(int j = row[0]; j < row[0] + n; j++){
            if(row[indx] != j){
                missing.push_back(j);
            }
            else{
                indx++;
            }
        }

        indx = n - 1;
        for(int j = 0; j < missing.size(); j++){
            if(missing[j] + row[indx] == (n + 1) * 2){
                rplc2[missing[j]] = row[indx];
                rplc2[row[indx]] = missing[j];
            }
            indx--;
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(rplc2[grid[i][j]] != 0){
                grid[i][j] = rplc2[grid[i][j]];
            }
        }
    }

    vector<int> rplc3(2 * n + 1, 0);
    for(int i = 0; i < n; i++){
        vector<int> col;
        for(int j = 0; j < n; j++){
            col.push_back(grid[j][i]);
        }
        vector<int> missing;
        sort(col.begin(), col.end());
        int indx = 0;
        for(int j = col[0]; j < col[0] + n; j++){
            if(col[indx] != j){
                missing.push_back(j);
            }
            else{
                indx++;
            }
        }

        indx = n - 1;
        for(int j = 0; j < missing.size(); j++){
            if(missing[j] + col[indx] == (n + 1) * 2){
                rplc3[missing[j]] = col[indx];
                rplc3[col[indx]] = missing[j];
            }
            indx--;
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(rplc3[grid[i][j]] != 0){
                grid[i][j] = rplc2[grid[i][j]];
            }
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << grid[i][j];
            if(j != n - 1){
                cout << ' ';
            }
        }
        cout << '\n';
    }
    
}