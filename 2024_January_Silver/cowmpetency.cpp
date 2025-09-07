#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool sortbysec(const vector<int> &a, const vector<int> &b){
    if(a[0] == b[0]){
        return a[1] > b[1];
    }
    return (a[0] > b[0]);
}

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int main(){
    // ios_base::sync_with_stdio(false);
    // cin.tie(NULL);
    // cout.tie(NULL);

    setIO("cowmpetency");
    int t;
    cin >> t;

    for(int _ = 0; _ < t; _++){
        int n, q, c;
        cin >> n >> q >> c;

        vector<int> scores;
        vector<vector<int>> queries;
        vector<int> max_scores;
        vector<int> replace(n, 1);
        int mx = 1;
        for(int i = 0; i < n; i++){
            int s;
            cin >> s;
            scores.push_back(s);
            mx = s > mx ? s : mx;
            max_scores.push_back(mx);
        }

        for(int i = 0; i < q; i++){
            int a, b;
            cin >> a >> b;
            a--;
            b--;
            queries.push_back({a, b});
        }
        sort(queries.begin(), queries.end());

        int indx = 0;
        int doable = 1;
        mx = 0;
        for(int i = 0; i < q; i++){
            int last_zero = -1;
            for(; indx <= queries[i][0]; indx++){
                if(scores[indx] == 0){
                    last_zero = indx;
                    scores[indx] = replace[indx];
                }
                mx = scores[indx] > mx ? scores[indx] : mx;
            }
            
            int b=  queries[i][1];
            if(mx < max_scores[b - 1]){
                if(last_zero == -1){
                    doable = 0;
                    break;
                }
                scores[last_zero] = max_scores[b - 1];
                mx = max_scores[b - 1];
            }
            
            if((scores[b] != 0 && scores[b] < mx + 1) || mx + 1 > c){
                doable = 0;
                break;
            }
            else{
                replace[b] = mx + 1;
            }
        }

        if(!doable){
            cout << -1 << '\n';
            continue;
        }

        for(; indx < n; indx++){
            if(scores[indx] == 0){
                scores[indx] = replace[indx];
            }
        }

        vector<int> new_max;
        mx = 0;
        for(int i = 0; i < n; i++){
            mx = scores[i] > mx ? scores[i] : mx;
            new_max.push_back(mx);
        }
        for(int i = 0; i < q; i++){
            if(new_max[queries[i][1]] > scores[queries[i][1]]){
                doable = 0;
                break;
            }
        }
        if(!doable){
            cout << -1 << '\n';
            continue;
        }

        for(int i = 0; i < n; i++){
            cout << scores[i];
            if(i != n - 1){
                cout << " ";
            }
        }
        cout << '\n';
    }
}