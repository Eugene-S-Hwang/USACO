//Supposed to be genome.cpp

#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    setIO("genome");

    int n;
    cin >> n;
    string s;
    cin >> s;

    vector<vector<int>> vs(n + 1, vector<int>(n + 1, 0));
    vector<int> pre(n), suff(n);
    for(int i = 0; i < n; i++){
        int indx = 0;
        for(int j = i - 1; j >= 0; j--){
            if(s[j] <= s[i]){
                indx = j + 1;
                break;
            }
        }
        pre[i] = indx;
    }
    for(int i = 0; i < n; i++){
        int indx = n - 1;
        for(int j = i + 1; j < n; j++){
            if(s[j] < s[i]){
                indx = j - 1;
                break;
            }
        }
        suff[i] = indx;
    }

    for(int i = 0; i < n; i++){
        for(int a = 1; a <= (n - pre[i]); a++){
            int s_l, l_l;
            if(suff[i] - pre[i] + 1 >= a){
                s_l = 1;
                l_l = n - i;
                if(l_l > a){
                    l_l = a;
                }
            }
            else{
                s_l = pre[i] + a - suff[i];
                l_l = n - i;
                if(l_l > a){
                    l_l = a;
                }
            }
            vs[a][s_l]++;
            if(l_l < n){
                vs[a][l_l + 1]--;
            }
        }
    }

    vector<int> result(n + 1, 0);
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= i; j++){
            vs[i][j] += vs[i][j - 1];
            result[vs[i][j]]++;
        }
    }
    
    for(int i = 1; i <= n; i++){
        cout << result[i] << endl;
    }
    
    return 0;
}