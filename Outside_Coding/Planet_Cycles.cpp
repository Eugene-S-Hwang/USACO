//https://cses.fi/problemset/task/1751/

#include <iostream>
#include <vector>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int n;
vector<int> planets, cycles, visited;

int main(){
    // setIO("test");
    cin >> n;
    cycles.resize(n);
    visited.resize(n, 0);

    for(int i = 0; i < n; i++){
        int p;
        cin >> p;
        planets.push_back(--p);
    }

    for(int i = 0; i < n; i++){
        if(!visited[i]){
            int tmp = 0;
            int a = i;
            vector<int> q;
            while(visited[a] == 0){
                visited[a] = 1;
                q.push_back(a);
                a = planets[a];
                tmp++;
            }
            tmp += cycles[a];
            if(cycles[a] == 0){
                bool incycle = 0;
                for(int j = 0; j < q.size(); j++){
                    if(q[j] == a){
                        incycle = 1;
                    }
                    if(incycle){
                        cycles[q[j]] = tmp;
                    }
                    else{
                        cycles[q[j]] = tmp--;
                    }
                }
            }
            else{
                for(int j = 0; j < q.size(); j++){
                    cycles[q[j]] = tmp--;
                }
            }
        }
    }

    for(int i = 0; i < n; i++){
        cout << cycles[i] << " ";
    }
}