#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

vector<int> tree;
int n;

int main(){
    // setIO("cowntagion");
    cin >> n;
    tree.resize(n);

    for(int i = 0; i < n - 1; i++){
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        tree[a]++;
        tree[b]++;
    }
    int result = n - 1;
    for(int i = 0; i < n; i++){
        if(tree[i] > 1 || i == 0){
            int children = tree[i];
            if(i != 0){
                children--;
            }
            int log_children = 0, pow = 1;
            while(pow <= children){
                log_children++;
                pow*=2;
            }
            result += log_children;
        }
    }
    cout << result << endl;
}