#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;
typedef pair<int, int> pii;
typedef long long ll;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int startindx;
vector<int> segtree;

int treesum(int s, int e){
    s += startindx;
    e += startindx;
    int result = 0;

    while(s <= e){
        if(s % 2 == 1){
            result += segtree[s];
            s++;
        }
        if(e % 2 == 0){
            result += segtree[e];
            e--;
        }
        s /= 2;
        e /= 2;
    }

    return result;
}

void valchange(int indx, int val){
    indx += startindx;
    int diff = val - segtree[indx];

    while(indx > 0){
        segtree[indx] += diff;
        indx /= 2;
    }
}

int main(){
    ios_base::sync_with_stdio(false);
	cin.tie(0);
    setIO("deforestation");

    int t;
    cin >> t;

    while(t--){
        int n, k;
        cin >> n >> k;
        
        vector<int> trees(n);

        for(int i = 0; i < n; i++){
            cin >> trees[i];
        }
        sort(trees.begin(), trees.end());

        int h = 0, tl = n, ts = 1;
        
        while(tl > 0){
            tl /= 2;
            h++;
            ts *= 2;
        }
        ts *= 2;

        segtree.resize(ts + 1);
        fill(segtree.begin(), segtree.end(), 0);
        startindx = ts/2 - 1;
        for(int i = startindx + 1; i <= startindx + n; i++){
            segtree[i] = 1;
        }
        
        for(int i = ts - 1; i > 1; i--){
            segtree[i / 2] += segtree[i];
        }

        vector<vector<pii>> restr(n);
        vector<int> stack;
        for(int i = 0; i < k; i++){
            int l, r, t;
            cin >> l >> r >> t;

            vector<int>::iterator up, low;
            up = upper_bound(trees.begin(), trees.end(), r);
            low = lower_bound(trees.begin(), trees.end(), l);
            int rindx = (up - trees.begin()) - 1;
            int lindx = low - trees.begin();

            int maxcut = rindx - lindx + 1 - t;
            restr[rindx].push_back({lindx, maxcut});
        }

        int result = 0;
        for(int r = 0; r < n; r++){
            stack.push_back(r);
            result += 1;
            if(restr[r].size() == 0){
                continue;
            }

            for(int j = 0; j < restr[r].size(); j++){
                int l = restr[r][j].first, maxcut = restr[r][j].second;
                int curr_cut = treesum(l, r);

                while(curr_cut > maxcut){
                    result--;
                    int last = stack.back();
                    stack.pop_back();
                    valchange(last, 0);
                    
                    curr_cut--;
                }
            }
        }

        cout << result << '\n';
    }
}