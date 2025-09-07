#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

/*
vector<int> grid;
vector<int> connect;
unordered_set<int> together, aset;
vector<int> a, b, b_same;

int main(){
    setIO("cyclecorrespondence");
    int n, k;
    cin >> n >> k;
    connect.resize(n);

    for(int i = 0; i < k; i++){
        int c;
        cin >> c;
        c--;
        together.insert(c);
        a.push_back(c);
        aset.insert(c);
        if(i != 0){
            connect[a[i  - 1]]=c;
        }
    }
    connect[k - 1] = a[0];

    for(int i = 0; i < k; i++){
        int c;
        cin >> c;
        c--;
        together.insert(c);
        b.push_back(c);
        if(aset.find(c) != aset.end()){
            b_same.push_back(i);
        }
    }

    vector<int> fvisited(n, 0), bvisited(n, 0);
    int fr = 0, br = 0;
    for(int i = 0; i < b_same.size(); i++){
        int indx = b_same[i];
        int c = b[indx];
        if(!fvisited[c]){
            fvisited[c] = 1;
            int forward = 1, tmp = indx;
            while(connect[c] != b[indx]){
                tmp = (tmp + 1) % k;
                if(connect[c] == b[tmp]){
                    fvisited[connect[c]] = 1;
                    forward++;
                }
                c = connect[c];
            }
            fr = forward > fr ? forward : fr;
        }
        c = b[indx];
        if(!bvisited[c]){
            bvisited[c] = 1;
            int backward = 1, tmp = indx;
            while(connect[c] != b[indx]){
                tmp = tmp - 1;
                if(tmp < 0){
                    tmp += k;
                }
                if(connect[c] == b[tmp]){
                    bvisited[connect[c]] = 1;
                    backward++;
                }
                c = connect[c];
            }
            br = backward > br ? backward : br;
        }
    }
    int res = fr > br ? fr : br;
    int other = n - together.size();
    cout << res + other << endl;


}
*/

int n, k;
vector<int> alist, blist;
unordered_set<int> inside;

int rotate(vector<int> a, vector<int> b){
    vector<int> rs(k, 0);
    vector<int> apos(n + 1, -1);
    
    for(int i = 0; i < k; i++){
        apos[a[i]] = i;
    }

    int result = 0;
    for(int i = 0; i < k; i++){
        if(apos[b[i]] != -1){
            if(i >= apos[b[i]]){
                rs[i - apos[b[i]]]++;
                result = rs[i - apos[b[i]]] > result ? rs[i - apos[b[i]]] : result;
            }
            else{
                rs[i - apos[b[i]] + k]++;
                result = rs[i - apos[b[i]] + k] > result ? rs[i - apos[b[i]] + k] : result;
            }
        }
    }

    return result;
}

int main(){
    // setIO("cyclecorrespondence");
    cin >> n >> k;

    for(int i = 0; i < k; i++){
        int a;
        cin >> a;
        alist.push_back(a);
        inside.insert(a);
    }
    for(int i = 0; i < k; i++){
        int a;
        cin >> a;
        blist.push_back(a);
        inside.insert(a);
    }

    int outside = n - inside.size();
    int forward_rotate = rotate(alist, blist);
    reverse(blist.begin(), blist.end());
    int backward_rotate = rotate(alist, blist);

    int result = forward_rotate > backward_rotate ? forward_rotate : backward_rotate;

    cout << result + outside << endl;
}