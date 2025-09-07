#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
} 

int n, q;
vector<int> vals;

void maketree(){
    for(int i = vals.size() - 1; i > 1; i--){
        vals[i / 2] = min(vals[i], vals[i / 2]);
    }
}

void changeval(int indx, int v){
    vals[indx] = v;
    while(indx > 0){
        vals[indx / 2] = min(vals[(indx / 2) * 2], vals[(indx / 2) * 2 + 1]);
        indx /= 2;
    }
}

int calc(int start, int finish){
    int result = 1e9;
    while(start <= finish){
        if(start % 2 == 1){
            result = min(result, vals[start]);
            start++;
        }
        if(finish % 2 == 0){
            result = min(result, vals[finish]);
            finish--;
        }
        start /= 2;
        finish /= 2;
    }

    return result;
}

int main(){
    // setIO("test");
    cin >> n >> q;

    int len = 1;
    while(len < n){
        len *= 2;
    }
    int rightindx = len;
    vals.resize(2 * len, 1e9);

    for(int i = 0; i < n; i++){
        cin >> vals[rightindx + i];
    }

    maketree();

    for(int i = 0; i < q; i++){
        int m, a, b;
        cin >> m >> a >> b;

        if(m == 1){
            a--;
            changeval(rightindx + a, b);
        }
        else if (m== 2){
            a--;
            b--;
            cout << calc(rightindx + a, rightindx + b) << endl;
        }
    }

    return 0;
}