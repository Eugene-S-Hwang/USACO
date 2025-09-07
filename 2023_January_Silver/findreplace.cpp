#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_set>
#include <algorithm>

using namespace std;

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

string alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

int main(){
    // setIO("findreplace");
    int t;
    cin >> t;

    for(int i = 0; i < t; i++){
        string s1, s2;
        cin >> s1 >> s2;
        int n = s1.size();

        map<char, char> change;
        unordered_set<int> check;
        map<char, int> changefrom;
        map<char, int> visited;
        int uniql = 0;
        bool stop = 0;
        int result = 0;

        for(int i = 0; i < n; i++){
            char a = s1[i], b = s2[i];
            if(change[a] && change[a] != b){
                stop =1;
                break;
            }
            if(check.find(b) == check.end()){
                uniql++;
            }
            // if(a != b){
            //     changefrom[b]++;
            //     result++;
            // }
            check.insert(b);
            change[a]= b;
        }
        if(stop || (uniql == 52 && s1 != s2)){
            cout << -1 << endl;
            continue;
        }
        
        for(char c: alphabet){
            if(change[c] && change[c] != c){
                changefrom[change[c]]++;
                result++;
            }
        }

        for(int i = 0; i < n; i++){
            char c = s1[i];
            if(!visited[c]){
                char tmpc = c;
                while(visited[tmpc] == 0){
                    visited[tmpc] = c;
                    tmpc = change[tmpc];
                }

                if(change[tmpc] != tmpc && visited[tmpc] == c){
                    char start = tmpc;
                    bool cycle = 1;
                    while(true){
                        if(changefrom[tmpc] > 1){
                            cycle = 0;
                        }
                        tmpc = change[tmpc];
                        if(tmpc == start){
                            break;
                        }
                    }
                    if(cycle){
                        result++;
                    }
                }
            }
            // if(!visited[c]){
            //     if(change[c] != c){
            //         int tmp = 0;
            //         int tmpc = c;
            //         bool cyclerep = 0;
            //         char cyclerepto = '_';
            //         while(visited[tmpc] == 0){
            //             visited[tmpc] = i + 1;
            //             if(change[tmpc] == tmpc){
            //                 break;
            //             }
            //             if(changefrom[change[tmpc]].size() > 1 && cyclerep == 0){
            //                 cyclerep = 1;
            //                 for(int tmpchar: changefrom[change[tmpc]]){
            //                     if(tmpchar != tmpc){
            //                         cyclerepto = tmpchar;
            //                         break;
            //                     }
            //                 }
            //             }
            //             tmpc = change[tmpc];
            //             tmp++;
            //         }
                    
            //         if(visited[tmpc] == i + 1 && change[tmpc] != tmpc){
            //             if(!cyclerep){
            //                 if(uniql == 52){
            //                     stop = 1;
            //                     cout << -1 << endl;
            //                     break;
            //                 }
            //                 tmp++;
            //             }
            //             if(visited[cyclerepto] != 0 && visited[cyclerepto] != i + 1){
            //                 tmp--;
            //             }
            //             else{
            //                 visited[cyclerepto] = i + 1;
            //             }
            //         }

            //         result += tmp;
            //     }
            // }

        }

        cout << result << endl;
    }
}