#include <iostream>
#include <vector>
#include <cmath>
#include <map>
#include <algorithm>
#include <set>

using namespace std;
typedef long long ll;
typedef pair<int, int> pii;


void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

bool desc(const pii& a, const pii& b){
    return a.second > b.second;
}

const int mod = 1e9 + 7;

int main(){
    // setIO("3");
    int n, m;
    cin >> n >> m;

    vector<set<int>> cnt(n + 1);
    vector<pii> edges;
    for(int i = 0; i < m; i++){
        int a, b;
        cin >> a >> b;
        cnt[a].insert(b);
        cnt[b].insert(a);
        edges.push_back({a, b});
    }
    
    int result = 0;
    int prev = -1;
    vector<vector<int>> fnd(n + 1);
    int indx = 0;
    while(prev != result){
        int s = edges.size();
        prev = result;
        for(; indx < s; indx++){
            int a = edges[indx].first, b = edges[indx].second;
            for(int j = 1; j <= n; j++){
                if(cnt[a].find(j) == cnt[a].end() && cnt[b].find(j) == cnt[b].end()){
                    if(cnt[a].size() > cnt[b].size()){
                        cnt[a].insert(j);
                        cnt[j].insert(a);
                        result += 1;
                        edges.push_back({a, j});
                    }
                    else{
                        cnt[b].insert(j);
                        cnt[j].insert(b);
                        result += 1;
                        edges.push_back({b, j});
                    }
                }
            }
        }
    }
    
    if(result > m){
        cout << m << '\n';
    }
    else{
        cout << result << '\n';
    }
}