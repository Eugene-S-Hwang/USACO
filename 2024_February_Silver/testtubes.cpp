//Silver #2
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <set>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

bool found = 0;
int p, m;

int main(){
    // setIO("testtubes");
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    for(int _ = 0; _ < t; _++){
        int n;
        cin >> n >> p;

        string t1, t2;
        cin >> t1 >> t2;

        char prev1 = '0', prev2 = '0';
        string tube1 = "", tube2 = "", b = "";
        for(int i = 0; i < n; i++){
            char color = t1[i];
            if(color != prev1){
                tube1 += t1.substr(i, 1);
                prev1 = color;
            }

            color = t2[i];
            if(color != prev2){
                tube2 += t2.substr(i, 1);
                prev2 = color;
            }
        }

        m = 0;
        if(t1[n - 1] == t2[n - 1]){
            // if(tube1.size() >= tube2.size()){
            //     tube1.pop_back();
            //     m++;
            // }
            // else{
            //     tube2.pop_back();
            //     m++;
            // }
            m++;
            if(tube1.size() + tube2.size() - 1 > 2){
                if((tube1.size() + tube2.size() - 1) % 2 == 0){
                    m += tube1.size() + tube2.size() - 1 - 1;
                }
                else{
                    m += tube1.size() + tube2.size() - 1;
                }
            }
        }
        else{
            if(tube1.size() + tube2.size() > 2){
                if((tube1.size() + tube2.size()) % 2 == 0){
                    m += tube1.size() + tube2.size() - 1;
                }
                else{
                    m += tube1.size() + tube2.size();
                }
            }
        }
        
        if(p == 1){
            cout << m << endl;
        }
        else{
            vector<pii> moves;
            
            while(!(tube1.size() == 1 && tube2.size() == 1 && b.size() == 0)){
                if(b.size() == 0){
                    if(tube1.size() != 0 && tube2.size() != 0){
                        if(tube1[tube1.size() - 1] == tube2[tube2.size() - 1]){
                            if(tube1.size() >= tube2.size()){
                                tube1.pop_back();
                                moves.push_back({1, 2});
                            }
                            else{
                                tube2.pop_back();
                                moves.push_back({2, 1});
                            }
                        }
                        else{
                            if(tube1.size() >= tube2.size() || tube1.size() == 2){
                                b = tube1.substr(tube1.size() - 1, 1);
                                tube1.pop_back();
                                moves.push_back({1, 3});
                            }
                            else{
                                b = tube2.substr(tube2.size() - 1, 1);
                                tube2.pop_back();
                                moves.push_back({2, 3});
                            }                     
                        }
                    }
                    else if(tube1.size() == 0){
                        tube1 = tube2.substr(tube2.size() - 1, 1);
                        tube2.pop_back();
                        moves.push_back({2, 1});
                    }
                    else if(tube2.size() == 0){
                        tube2 = tube1.substr(tube1.size() - 1, 1);
                        tube1.pop_back();
                        moves.push_back({1, 2});
                    }
                }
                else{
                    if(tube1.size() != 0 && tube2.size() != 0){
                        if(tube1[tube1.size() - 1] == tube2[tube2.size() - 1] && tube1[tube1.size() - 1] == b[b.size() - 1]){
                            if(tube1.size() >= tube2.size()){
                                tube1.pop_back();
                                moves.push_back({1, 2});
                            }
                            else{
                                tube2.pop_back();
                                moves.push_back({2, 1});
                            }
                        }
                        else if(tube1[tube1.size() - 1] == b[b.size() - 1] && tube2[tube2.size() - 1] != b[b.size() - 1]){
                            if(tube1.size() == 1 && tube2.size() == 1){
                                b.pop_back();
                                moves.push_back({3, 1});
                            }
                            else{
                                tube1.pop_back();
                                moves.push_back({1, 3});
                            }
                        }
                        else if(tube2[tube2.size() - 1] == b[b.size() - 1] && tube1[tube1.size() - 1] != b[b.size() - 1]){
                            if(tube1.size() == 1 && tube2.size() == 1){
                                b.pop_back();
                                moves.push_back({3, 2});
                            }
                            else{
                                tube2.pop_back();
                                moves.push_back({2, 3});
                            }
                        }
                        else if(tube2[tube2.size() - 1] == tube1[tube1.size() - 1] && tube2[tube2.size() - 1] != b[b.size() - 1]){
                            if(tube1.size() >= tube2.size()){
                                tube1.pop_back();
                                moves.push_back({1, 2});
                            }
                            else{
                                tube2.pop_back();
                                moves.push_back({2, 1});
                            }
                        }
                    }
                    else if(tube1.size() == 0){
                        if(tube2[tube2.size() - 1] == b[b.size() - 1]){
                            tube2.pop_back();
                            moves.push_back({2, 3});
                        }
                        else{
                            if(tube2.size() == 1){
                                tube1 = b.substr(b.size() - 1, 1);
                                b.pop_back();
                                moves.push_back({3, 1});
                            }
                            else{
                                tube1 = tube2.substr(tube2.size() - 1, 1);
                                tube2.pop_back();
                                moves.push_back({2, 1});
                            }
                        }
                    }
                    else{
                        if(tube1[tube1.size() - 1] == b[b.size() - 1]){
                            tube1.pop_back();
                            moves.push_back({1, 3});
                        }
                        else{
                            if(tube1.size() == 1){
                                tube2 = b.substr(b.size() - 1, 1);
                                b.pop_back();
                                moves.push_back({3, 2});
                            }
                            else{
                                tube2 = tube1.substr(tube1.size() - 1, 1);
                                tube1.pop_back();
                                moves.push_back({1, 2});
                            }
                        }
                    }
                }
            }

            if(p == 3){
                cout << m << endl;
                for(int i = 0; i < moves.size(); i++){
                    cout << moves[i].first << " " << moves[i].second << '\n';
                }
            }
            else{
                cout << moves.size() << endl;
                for(int i = 0; i < moves.size(); i++){
                    cout << moves[i].first << " " << moves[i].second << '\n';
                }
            }
            
        }
    }

    return 0;
}